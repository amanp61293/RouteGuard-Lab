#include "routeguard/engine.hpp"
#include <stdexcept>
#include <iostream>
using namespace routeguard;
static void check(bool ok, const char* why) {if(!ok) throw std::runtime_error(why);}
static Route route(int rel, vector<int> path) {return {"192.0.2.0/24",path,path.front(),rel,false};}
int main() try {
    check(isBetterRoute(route(3,{1,2,3}),route(2,{4})),"customer priority");
    check(isBetterRoute(route(2,{1}),route(2,{1,2})),"shortest path");
    check(isBetterRoute(route(2,{1,2}),route(2,{1,3})),"lexicographic tie");
    check(!isBetterRoute(route(2,{1,2}),route(2,{1,2})),"equal route");
    for(int rel=0;rel<=3;++rel) for(int target=1;target<=3;++target)
        check(canExport(route(rel,{1}),target)==(target==1||rel==0||rel==3),"export matrix");
    check(containsASN(route(2,{1,2,3}),2),"loop membership");
    check(!containsASN(route(2,{1,2,3}),4),"nonmember");
    Graph g{{1,{1,{}, {2}, {}, {}}},{2,{2,{1},{},{},{}}}};
    Simulation blocked(g,{1}); blocked.run({{2,"192.0.2.0/24",true}});
    check(blocked.graph().at(1).routes.empty(),"ROV rejection");
    Simulation open(g,{}); open.run({{2,"192.0.2.0/24",true}});
    check(open.graph().at(1).routes.size()==1,"ROV isolation and acceptance");
    check(g.at(1).routes.empty(),"input graph unmodified");
    bool rejected=false; try {open.run({});} catch(const std::logic_error&) {rejected=true;}
    check(rejected,"single-use contract");
    std::cout<<"Policy tests passed\n"; return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<'\n'; return 1;}
