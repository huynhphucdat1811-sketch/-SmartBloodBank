#include "crow.h"
#include "allocation.hpp"
#include <fstream>
#include <sstream>
#include <mutex>
using namespace bloodbank;

crow::response json(std::string body,int status=200) {
    crow::response r(status,std::move(body));
    r.set_header("Content-Type","application/json");
    r.set_header("Cache-Control","no-store");
    return r;
}
int main() {
    crow::SimpleApp app;
    Inventory inventory;
    Allocation allocation;
    std::mutex mutex;
    int today=0;
    for(int i=0;i<8;++i) {
        inventory.add(Blood(i),3+i);
        inventory.add(Blood(i),12+i);
    }
    inventory.add(Blood::O_NEG,0); // expired example
    allocation.enqueue(Blood::A_POS,2,2);
    allocation.enqueue(Blood::O_NEG,3,1);

    CROW_ROUTE(app,"/")([](){
        std::ifstream file("static/index.html");
        if(!file) return crow::response(404,"Run from the SmartBloodBank directory");
        std::ostringstream s; s<<file.rdbuf();
        crow::response r(s.str());
        r.set_header("Content-Type","text/html; charset=utf-8");
        return r;
    });
    CROW_ROUTE(app,"/api/matrix/<int>")([](int component){
        if(component<0||component>1) return json("{\"error\":\"Invalid component\"}",400);
        const auto m=compatibilityMatrix(Component(component));
        std::ostringstream s; s<<"[";
        for(int d=0;d<8;++d) {
            if(d) s<<",";
            s<<"[";
            for(int r=0;r<8;++r) {if(r)s<<",";s<<(m[d][r]?"true":"false");}
            s<<"]";
        }
        s<<"]"; return json(s.str());
    });
    CROW_ROUTE(app,"/api/state")([&](){
        std::lock_guard<std::mutex> lock(mutex);
        std::ostringstream s; s<<"{\"day\":"<<today<<",\"counts\":[";
        for(int d=0;d<8;++d) {if(d)s<<",";s<<inventory.usableCount(Blood(d),today);}
        s<<"],\"bags\":[";
        bool first=true;
        for(auto b:inventory.list()) {
            if(!first)s<<",";
            first=false;
            s<<"{\"id\":"<<b.id<<",\"group\":"<<bits(b.group)<<",\"expiry\":"<<b.expiryDay<<"}";
        }
        s<<"],\"requests\":[";
        first=true;
        for(auto r:allocation.pending()) {
            if(!first)s<<",";
            first=false;
            s<<"{\"id\":"<<r.id<<",\"group\":"<<bits(r.group)<<",\"priority\":"<<r.priority<<",\"units\":"<<r.units<<"}";
        }
        s<<"]}";return json(s.str());
    });
    CROW_ROUTE(app,"/api/bags/<int>/<int>").methods(crow::HTTPMethod::POST)([&](int group,int days){
        if(!validBlood(group)||days<1||days>365) return json("{\"error\":\"Invalid bag\"}",400);
        std::lock_guard<std::mutex> lock(mutex);
        int id=inventory.add(Blood(group),today+days);
        return json("{\"id\":"+std::to_string(id)+"}",201);
    });
    CROW_ROUTE(app,"/api/requests/<int>/<int>/<int>").methods(crow::HTTPMethod::POST)([&](int group,int urgency,int amount){
        if(!validBlood(group)||urgency<1||urgency>3||amount<1||amount>100) return json("{\"error\":\"Invalid request\"}",400);
        std::lock_guard<std::mutex> lock(mutex);
        int id=allocation.enqueue(Blood(group),urgency,amount);
        return json("{\"id\":"+std::to_string(id)+"}",201);
    });
    CROW_ROUTE(app,"/api/process").methods(crow::HTTPMethod::POST)([&](){
        std::lock_guard<std::mutex> lock(mutex);
        auto a=allocation.processNext(inventory,today);
        const char* status=a.status==AllocationResult::Status::Fulfilled?"fulfilled":
                           a.status==AllocationResult::Status::Insufficient?"insufficient":"empty";
        std::ostringstream s; s<<"{\"status\":\""<<status<<"\",\"requestId\":"<<a.requestId<<",\"bags\":[";
        for(size_t i=0;i<a.bags.size();++i){if(i)s<<",";s<<a.bags[i].id;}
        s<<"]}";return json(s.str());
    });
    CROW_ROUTE(app,"/api/advance").methods(crow::HTTPMethod::POST)([&](){
        std::lock_guard<std::mutex> lock(mutex);
        if(today>=36500) return json("{\"error\":\"Day limit\"}",400);
        ++today;return json("{\"day\":"+std::to_string(today)+"}");
    });
    CROW_ROUTE(app,"/api/discard").methods(crow::HTTPMethod::POST)([&](){
        std::lock_guard<std::mutex> lock(mutex);
        int n=inventory.discardExpired(today);
        return json("{\"discarded\":"+std::to_string(n)+"}");
    });
    app.bindaddr("127.0.0.1").port(8080).run();
}
