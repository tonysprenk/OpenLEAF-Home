#pragma once

#include <optional>
#include <string>

namespace dashboard {

struct Readings {
    std::optional<int> charge_percent;
    std::optional<int> range_km;
    std::optional<int> power_kw;
};

enum class Page { home, energy };
enum class Touch { press, move, release, cancel };

struct Button {
    int x, y, width, height;
    bool contains(int px, int py) const {
        return px >= x && px < x + width && py >= y && py < y + height;
    }
};

inline Button button(Page page) {
    return page == Page::home ? Button{24, 342, 240, 114} : Button{402, 8, 196, 57};
}

// The supervisor keeps the input endpoint alive while replacing the view.
// A gesture belongs to the view that received its press.
class Supervisor {
    struct View {
        Page page = Page::home;
        bool pressed = false;
    };
    std::optional<View> view_{View{}};

public:
    void restart() { view_.emplace(); }
    Page page() const { return view_->page; }

    bool input(Touch event, int x, int y) {
        auto& view = *view_;
        const bool inside = button(view.page).contains(x, y);
        if (event == Touch::press) {
            view.pressed = inside;
            return false;
        }
        if (event == Touch::move && inside) return false;
        const bool activate = event == Touch::release && inside && view.pressed;
        view.pressed = false;
        if (activate)
            view.page = view.page == Page::home ? Page::energy : Page::home;
        return activate;
    }
};

std::string svg(Page page, const Readings& readings);

} // namespace dashboard
