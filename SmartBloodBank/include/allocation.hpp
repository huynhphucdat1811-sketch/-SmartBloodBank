#pragma once
#include "inventory.hpp"
#include <queue>
namespace bloodbank {
struct Request {
    int id;
    Blood group;
    int priority; // operator-assigned simulation parameter, not clinical triage
    int units;
};
struct RequestPriority {
    bool operator()(const Request& a,const Request& b) const {
        if(a.priority!=b.priority) return a.priority<b.priority;
        return a.id>b.id;
    }
};
struct AllocationResult {
    enum class Status { Empty, Insufficient, Fulfilled };
    Status status=Status::Empty;
    int requestId=0;
    std::vector<Bag> bags;
};
class Allocation {
public:
    int enqueue(Blood group,int priority,int units);
    std::vector<Request> pending() const;
    // Baseline: exact group first, then FEFO across remaining compatible groups.
    // All-or-nothing. If the highest-priority request is short, it stays queued.
    AllocationResult processNext(Inventory& inventory,int today);
private:
    std::priority_queue<Request,std::vector<Request>,RequestPriority> requests_;
    int nextId_=1;
};
}
