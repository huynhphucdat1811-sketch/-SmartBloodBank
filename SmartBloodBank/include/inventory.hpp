#pragma once
#include "blood.hpp"
#include <optional>
#include <queue>
#include <vector>
namespace bloodbank {
// Simulated units only, RBC stock. Days are relative to the simulation start.
struct Bag {
    int id;
    Blood group;
    int expiryDay; // not usable on/after this day
};
struct EarliestExpiry {
    bool operator()(const Bag& a,const Bag& b) const {
        if(a.expiryDay!=b.expiryDay) return a.expiryDay>b.expiryDay;
        return a.id>b.id;
    }
};
class Inventory {
public:
    int add(Blood group,int expiryDay);
    std::vector<Bag> list() const;
    std::optional<Bag> peekFEFO(Blood group,int today);
    std::optional<Bag> takeFEFO(Blood group,int today);
    int usableCount(Blood group,int today) const;
    // Physical disposal is simulated by explicitly removing expired entries.
    int discardExpired(int today);
private:
    std::array<std::priority_queue<Bag,std::vector<Bag>,EarliestExpiry>,8> heaps_;
    int nextId_=1;
};
}
