#include "allocation.hpp"
#include <stdexcept>
namespace bloodbank {
int Allocation::enqueue(Blood group,int priority,int units) {
    if(!validBlood(static_cast<int>(group)) || priority<1 || priority>3 || units<1 || units>100)
        throw std::invalid_argument("Invalid simulated request");
    const int id=nextId_++;
    requests_.push({id,group,priority,units});
    return id;
}
std::vector<Request> Allocation::pending() const {
    auto queue=requests_; std::vector<Request> result;
    while(!queue.empty()) {result.push_back(queue.top());queue.pop();}
    return result;
}
AllocationResult Allocation::processNext(Inventory& inventory,int today) {
    if(requests_.empty()) return {};
    const Request r=requests_.top();
    int available=0;
    for(int d=0;d<8;++d) {
        auto group=static_cast<Blood>(d);
        if(compatible(group,r.group,Component::RBC)) available+=inventory.usableCount(group,today);
    }
    if(available<r.units) return {AllocationResult::Status::Insufficient,r.id,{}};
    AllocationResult out{AllocationResult::Status::Fulfilled,r.id,{}};
    for(int i=0;i<r.units;++i) {
        auto candidate=inventory.peekFEFO(r.group,today);
        if(!candidate) {
            for(int d=0;d<8;++d) {
                auto group=static_cast<Blood>(d);
                if(!compatible(group,r.group,Component::RBC)) continue;
                auto b=inventory.peekFEFO(group,today);
                if(b && (!candidate || EarliestExpiry{}(*candidate,*b))) candidate=b;
            }
        }
        if(!candidate) throw std::logic_error("Stock changed during allocation");
        auto bag=inventory.takeFEFO(candidate->group,today);
        if(!bag) throw std::logic_error("Bag no longer available");
        out.bags.push_back(*bag);
    }
    requests_.pop();
    return out;
}
}
