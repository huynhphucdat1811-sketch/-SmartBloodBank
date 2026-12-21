#include "blood.hpp"
#include <stdexcept>
namespace bloodbank {
std::string_view name(Blood b) {
    constexpr std::array<std::string_view,8> labels{"O-", "A-", "B-", "AB-", "O+", "A+", "B+", "AB+"};
    return labels.at(bits(b));
}
bool compatible(Blood donor, Blood recipient, Component component) {
    const unsigned d=bits(donor), r=bits(recipient);
    if(d>7 || r>7) throw std::invalid_argument("Invalid blood group");
    if(component == Component::RBC) return (d & ~r)==0;
    if(component == Component::Plasma) return ((r&3u)&~(d&3u))==0;
    throw std::invalid_argument("Invalid component");
}
Matrix compatibilityMatrix(Component component) {
    Matrix result{};
    for(int d=0;d<8;++d) for(int r=0;r<8;++r)
        result[d][r]=compatible(static_cast<Blood>(d),static_cast<Blood>(r),component);
    return result;
}
}
