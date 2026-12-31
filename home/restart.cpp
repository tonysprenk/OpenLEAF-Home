// Build with c++ -std=c++17 -Wall -Wextra -pedantic restart.cpp -o restart
#include "home.hpp"

#include <chrono>
#include <csignal>
#include <initializer_list>
#include <iostream>
#include <poll.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

namespace {
using namespace dashboard;

// One command and one acknowledgement in flight at a time.
enum Event : unsigned char { energyDown, energyUp, homeDown, homeUp };
enum Reply : unsigned char { stayedHome, openedEnergy, stayedEnergy, returnedHome };

template<class Byte>
bool receive(int fd, Byte& byte) {
    pollfd input{fd, POLLIN, 0};
    return poll(&input, 1, 2000) == 1 && read(fd, &byte, 1) == 1;
}

[[noreturn]] void child(int fd, int count) {
    Supervisor ui;
    for (int i = 0; i < count; ++i) {
        Event event{};
        if (!receive(fd, event)) _exit(2);
        const bool down = event == energyDown || event == homeDown;
        const bool energy = event == energyDown || event == energyUp;
        const bool changed = ui.input(down ? Touch::press : Touch::release,
                                      energy ? 130 : 500, energy ? 400 : 32);
        const Reply reply = ui.page() == Page::home
            ? (changed ? returnedHome : stayedHome)
            : (changed ? openedEnergy : stayedEnergy);
        if (write(fd, &reply, 1) != 1) _exit(3);
    }
    _exit(0);
}

bool exitedCleanly(pid_t pid) {
    using namespace std::chrono;
    const auto deadline = steady_clock::now() + seconds(3);
    do {
        int status = 0;
        const pid_t result = waitpid(pid, &status, WNOHANG);
        if (result == pid) return WIFEXITED(status) && WEXITSTATUS(status) == 0;
        if (result < 0) return false;
        poll(nullptr, 0, 10);
    } while (steady_clock::now() < deadline);
    return false;
}

struct Step {
    Event event;
    Reply expected;
    const char* description;
};

bool run(std::initializer_list<Step> steps) {
    int pair[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, pair) != 0) return false;
    const pid_t pid = fork();
    if (pid == 0) {
        close(pair[0]);
        child(pair[1], static_cast<int>(steps.size()));
    }
    close(pair[1]);
    bool ok = pid > 0;
    for (const auto& step : steps) {
        Reply reply{};
        if (!ok || write(pair[0], &step.event, 1) != 1 ||
            !receive(pair[0], reply) || reply != step.expected) {
            std::cerr << "Failed at " << step.description << '\n';
            ok = false;
            break;
        }
    }
    close(pair[0]);
    return pid > 0 && exitedCleanly(pid) && ok;
}
} // namespace

int main() {
    if (std::signal(SIGPIPE, SIG_IGN) == SIG_ERR) return 1;
    if (!run({{energyDown, stayedHome, "initial press"}})) return 1;
    std::cout << "First child acknowledged the press and exited\n";
    if (!run({{energyUp, stayedHome, "stale release"},
              {energyDown, stayedHome, "fresh press"},
              {energyUp, openedEnergy, "fresh release"},
              {homeDown, stayedEnergy, "return press"},
              {homeUp, returnedHome, "return release"}})) return 1;
    std::cout << "Second child ignored the stale release, opened Energy on the "
                 "first tap and returned Home\n";
}
