#pragma once
#include <array>
#include <cstdint>
#include <string_view>

namespace bloodbank {
enum class Blood : std::uint8_t { O_NEG=0, A_NEG, B_NEG, AB_NEG, O_POS, A_POS, B_POS, AB_POS };
enum class Component { RBC, Plasma };
constexpr bool validBlood(int n) { return n >= 0 && n < 8; }
constexpr unsigned bits(Blood b) { return static_cast<unsigned>(b); }
std::string_view name(Blood b);
bool compatible(Blood donor, Blood recipient, Component component);
using Matrix = std::array<std::array<bool,8>,8>;
Matrix compatibilityMatrix(Component component);
}
