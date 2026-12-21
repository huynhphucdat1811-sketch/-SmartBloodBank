#include "allocation.hpp"
#include <cassert>
#include <iostream>
using namespace bloodbank;
int main() {
    // All 64 cases checked by independent antigen presence conditions.
    for(int d=0;d<8;++d) for(int r=0;r<8;++r) {
        bool expectedRbc=true,expectedPlasma=true;
        for(int i=0;i<3;++i) {
            const bool donor=(d>>i)&1, recipient=(r>>i)&1;
            if(donor&&!recipient) expectedRbc=false;
            if(i<2&&recipient&&!donor) expectedPlasma=false;
        }
        assert(compatible(Blood(d),Blood(r),Component::RBC)==expectedRbc);
        assert(compatible(Blood(d),Blood(r),Component::Plasma)==expectedPlasma);
    }
    Inventory stock;
    auto a=stock.add(Blood::A_POS,12);
    auto b=stock.add(Blood::A_POS,2);
    auto c=stock.add(Blood::O_NEG,1);
    stock.add(Blood::A_POS,0);
    assert(stock.usableCount(Blood::A_POS,0)==2);
    assert(stock.peekFEFO(Blood::A_POS,0)->id==b);
    Allocation requests;
    auto low=requests.enqueue(Blood::A_POS,1,1);
    auto high=requests.enqueue(Blood::A_POS,3,3);
    auto fulfilled=requests.processNext(stock,0);
    assert(fulfilled.status==AllocationResult::Status::Fulfilled);
    assert(fulfilled.requestId==high);
    assert(fulfilled.bags.size()==3);
    assert(fulfilled.bags[0].id==b && fulfilled.bags[1].id==a && fulfilled.bags[2].id==c);
    auto shortfall=requests.processNext(stock,0);
    assert(shortfall.status==AllocationResult::Status::Insufficient && shortfall.requestId==low);
    assert(requests.pending().size()==1);
    assert(stock.discardExpired(0)==1);
    assert(stock.list().empty());
    std::cout<<"PASS: 128 compatibility cases, FEFO, expiry, priority and shortage.\n";
}
