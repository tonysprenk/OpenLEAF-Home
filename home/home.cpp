#include "home.hpp"

#include <algorithm>
#include <locale>
#include <sstream>

namespace dashboard {
namespace {
std::string value(std::optional<int> reading, const char* unit) {
    return reading ? std::to_string(*reading) + unit : "Unavailable";
}
} // namespace

std::string svg(Page page, const Readings& r) {
    const bool home = page == Page::home;
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="800" height="480" viewBox="0 0 800 480">
<defs>
  <linearGradient id="sky" x2="0" y2="1">
    <stop stop-color="#123248"/><stop offset="1" stop-color="#54b2b4"/>
  </linearGradient>
</defs>
<rect width="800" height="480" fill="#091e2d"/>
<g font-family="sans-serif" fill="#f3fbff">
)svg";
    auto text = [&](int x, int y, int size, const std::string& label,
                    const char* color = "#f3fbff") {
        out << "<text x=\"" << x << "\" y=\"" << y << "\" font-size=\"" << size
            << "\" fill=\"" << color << "\">" << label << "</text>\n";
    };
    constexpr auto mint = "#76efcb";
    constexpr auto muted = "#abc8d5";
    text(32, 49, 32, home ? "Home" : "Energy");
    text(652, 44, 16, "DEMO DATA", muted);
    if (home) {
        out << R"svg(<rect x="304" y="82" width="472" height="236" rx="18" fill="url(#sky)"/>
<circle cx="640" cy="170" r="44" fill="#ffe5ae"/>
<path fill="#276379" d="M304 192L398 129 564 241 730 159 776 188V290H304Z"/>
<path fill="#184359" d="M304 172L541 251 776 211V300H304Z"/>
<path fill="#102f43" d="M304 229L515 253 776 239V300Q776 318 758 318H322Q304 318 304 300Z"/>
<path fill="#4a7685" d="M545 248Q690 261 473 318H376Q653 260 545 248Z"/>
<path stroke="#fdf1cc" stroke-width="3" stroke-dasharray="14 12" fill="none" d="M423 318Q657 261 548 249"/>
)svg";
        text(32, 132, 21, "Estimated range", muted);
        text(32, 204, r.range_km ? 52 : 32, value(r.range_km, " km"));
        text(32, 263, 21, "Battery", muted);
        text(32, 304, 32, value(r.charge_percent, " %"), mint);
        text(304, 389, 20, "Motor power", muted);
        text(304, 433, 32, value(r.power_kw, " kW"));
    } else {
        text(36, 132, 21, "Motor power", muted);
        text(36, 200, 52, value(r.power_kw, " kW"));
        out << R"svg(<rect x="40" y="234" width="720" height="20" rx="10" fill="#294a60"/>
)svg";
        if (r.power_kw) {
            const int extent = std::clamp(*r.power_kw, -30, 90) * 6;
            out << "<rect x=\"" << 220 + std::min(extent, 0)
                << "\" y=\"234\" width=\"" << std::max(extent, -extent)
                << "\" height=\"20\" fill=\"" << (extent < 0 ? mint : "#ffc982") << "\"/>\n";
        }
        out << "<path d=\"M220 224V264\" stroke=\"white\" stroke-width=\"3\"/>\n";
        text(40, 294, 18, "-30 kW", muted);
        text(214, 294, 18, "0", muted);
        text(700, 294, 18, "90 kW", muted);
        text(36, 374, 21, "Battery", muted);
        text(36, 424, 36, value(r.charge_percent, " %"), mint);
        text(400, 374, 21, "Estimated range", muted);
        text(400, 424, 36, value(r.range_km, " km"));
    }
    const auto b = button(page);
    out << "<rect x=\"" << b.x << "\" y=\"" << b.y << "\" width=\"" << b.width
        << "\" height=\"" << b.height << "\" rx=\"14\" fill=\"#76efcb\"/>\n";
    text(b.x + 26, b.y + b.height / 2 + 9, 26, home ? "Energy  →" : "←  Home", "#091e2d");
    out << "</g></svg>\n";
    return out.str();
}
} // namespace dashboard
