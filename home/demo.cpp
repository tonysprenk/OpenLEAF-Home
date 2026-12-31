#include "home.hpp"

#include <fstream>
#include <iostream>

using namespace dashboard;

static bool save(const char* path, const std::string& data) {
    std::ofstream file(path);
    file << data;
    file.close();
    if (file) return true;
    std::cerr << "Could not write " << path << '\n';
    return false;
}

int main() {
    Supervisor ui;
    const Readings example{72, 168, 0};
    if (!save("home.svg", svg(ui.page(), example))) return 1;

    ui.input(Touch::press, 130, 400);
    ui.restart();
    if (ui.input(Touch::release, 130, 400) || ui.page() != Page::home) {
        std::cerr << "Stale release changed the page\n";
        return 1;
    }
    std::cout << "Stale release ignored after restart\n";

    ui.input(Touch::press, 130, 400);
    if (!ui.input(Touch::release, 130, 400) || ui.page() != Page::energy) {
        std::cerr << "First fresh tap failed\n";
        return 1;
    }
    std::cout << "First fresh tap opened Energy\n";
    return save("energy.svg", svg(ui.page(), {72, 168, -12})) &&
           save("missing.svg", svg(ui.page(), {})) ? 0 : 1;
}
