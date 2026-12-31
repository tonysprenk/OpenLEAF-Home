#include "home.hpp"

#include <cassert>
#include <iostream>

using namespace dashboard;

int main() {
    Supervisor ui;
    for (int i = 0; i < 10; ++i) {
        assert(!ui.input(Touch::press, 24, 342));
        ui.restart();
        assert(!ui.input(Touch::release, 24, 342));
        assert(ui.page() == Page::home);
        assert(!ui.input(Touch::press, 24, 342));
        assert(ui.input(Touch::release, 263, 455));
        assert(ui.page() == Page::energy);
        assert(!ui.input(Touch::release, 500, 32));
        assert(!ui.input(Touch::press, 500, 32));
        assert(ui.input(Touch::release, 500, 32));
        assert(ui.page() == Page::home);
    }

    for (auto event : {Touch::move, Touch::cancel}) {
        ui.input(Touch::press, 100, 400);
        ui.input(event, event == Touch::move ? 264 : 100, 400);
        assert(!ui.input(Touch::release, 100, 400));
    }
    ui.input(Touch::press, 100, 400);
    assert(!ui.input(Touch::release, 100, 456));
    assert(ui.page() == Page::home);

    for (auto page : {Page::home, Page::energy}) {
        const auto zero = svg(page, {0, 0, 0});
        const auto missing = svg(page, {});
        for (auto label : {">0 km<", ">0 %<", ">0 kW<"}) {
            assert(zero.find(label) != std::string::npos);
            assert(missing.find(label) == std::string::npos);
        }
        assert(missing.find("Unavailable") != std::string::npos);
        assert(zero.find("Unavailable") == std::string::npos);
    }
    std::cout << "Touch and reading tests passed\n";
}
