#include "inventory.hpp"
#include <stdexcept>
#include <algorithm>
namespace bloodbank {
int Inventory::add(Blood group,int expiryDay) {
    if(!validBlood(static_cast<int>(group)) || expiryDay<0)
        throw std::invalid_argument("Invalid bag");
    const int id=nextId_++;
    heaps_.at(bits(group)).push({id,group,expiryDay});
    return id;
}
std::vector<Bag> Inventory::list() const {
    std::vector<Bag> out;
    for(auto h:heaps_) while(!h.empty()) {out.push_back(h.top());h.pop();}
    return out;
}
std::optional<Bag> Inventory::peekFEFO(Blood group,int today) {
    // Inspect a copy so expired stock remains visible until discardExpired.
    auto h=heaps_.at(bits(group));
    while(!h.empty() && h.top().expiryDay<=today) h.pop();
    if(h.empty()) return std::nullopt;
    return h.top();
}
std::optional<Bag> Inventory::takeFEFO(Blood group,int today) {
    auto& h=heaps_.at(bits(group));
    std::vector<Bag> expired;
    while(!h.empty() && h.top().expiryDay<=today) {expired.push_back(h.top());h.pop();}
    std::optional<Bag> result;
    if(!h.empty()) {result=h.top();h.pop();}
    for(const auto& b:expired) h.push(b);
    return result;
}
int Inventory::usableCount(Blood group,int today) const {
    auto h=heaps_.at(bits(group)); int n=0;
    while(!h.empty()) {if(h.top().expiryDay>today) ++n; h.pop();}
    return n;
}
int Inventory::discardExpired(int today) {
    int n=0;
    for(auto& h:heaps_) while(!h.empty() && h.top().expiryDay<=today) {h.pop();++n;}
    return n;
}
}
