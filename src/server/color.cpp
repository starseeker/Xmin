#include "xmin/server/color.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <string>

namespace xmin::server {
namespace {

struct NamedColor {
    const char *name;
    std::uint32_t rgb;
};

constexpr NamedColor named_colors[]{
#include "x11_colors.inc"
};

std::optional<std::uint16_t>
hex_component(std::string_view digits)
{
    std::uint16_t value = 0;
    for (const char digit : digits) {
        value = static_cast<std::uint16_t>(value << 4);
        if (digit >= '0' && digit <= '9')
            value = static_cast<std::uint16_t>(value + digit - '0');
        else if (digit >= 'a' && digit <= 'f')
            value = static_cast<std::uint16_t>(value + digit - 'a' + 10);
        else if (digit >= 'A' && digit <= 'F')
            value = static_cast<std::uint16_t>(value + digit - 'A' + 10);
        else
            return std::nullopt;
    }
    if (digits.size() == 1)
        return static_cast<std::uint16_t>(value * 0x1111U);
    if (digits.size() == 2)
        return static_cast<std::uint16_t>(value * 0x0101U);
    return value;
}

} // namespace

std::optional<RgbColor>
parse_color(std::string_view name)
{
    if (!name.empty() && name.front() == '#' &&
        (name.size() == 4 || name.size() == 7 || name.size() == 13)) {
        const std::size_t digits = (name.size() - 1) / 3;
        const auto red = hex_component(name.substr(1, digits));
        const auto green = hex_component(name.substr(1 + digits, digits));
        const auto blue = hex_component(name.substr(1 + digits * 2, digits));
        if (red && green && blue)
            return RgbColor{*red, *green, *blue};
        return std::nullopt;
    }

    std::string normalized;
    normalized.reserve(name.size());
    for (const char character : name) {
        const auto byte = static_cast<unsigned char>(character);
        if (!std::isspace(byte))
            normalized.push_back(static_cast<char>(std::tolower(byte)));
    }
    const auto found = std::lower_bound(
        std::begin(named_colors), std::end(named_colors), normalized,
        [](const NamedColor &candidate, const std::string &wanted) {
            return std::string_view(candidate.name) < wanted;
        });
    if (found == std::end(named_colors) || found->name != normalized)
        return std::nullopt;

    return RgbColor{
        static_cast<std::uint16_t>((found->rgb >> 16U) * 0x0101U),
        static_cast<std::uint16_t>(((found->rgb >> 8U) & 0xffU) * 0x0101U),
        static_cast<std::uint16_t>((found->rgb & 0xffU) * 0x0101U),
    };
}

std::uint32_t
true_color_pixel(RgbColor color) noexcept
{
    return (static_cast<std::uint32_t>(color.red >> 8) << 16) |
        (static_cast<std::uint32_t>(color.green >> 8) << 8) |
        static_cast<std::uint32_t>(color.blue >> 8);
}

RgbColor
true_color_rgb(std::uint32_t pixel) noexcept
{
    const auto red = static_cast<std::uint16_t>((pixel >> 16) & 0xffU);
    const auto green = static_cast<std::uint16_t>((pixel >> 8) & 0xffU);
    const auto blue = static_cast<std::uint16_t>(pixel & 0xffU);
    return RgbColor{
        static_cast<std::uint16_t>(red * 0x0101U),
        static_cast<std::uint16_t>(green * 0x0101U),
        static_cast<std::uint16_t>(blue * 0x0101U),
    };
}

} // namespace xmin::server
