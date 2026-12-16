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
    // ASN order differs from topology order; two equally ranked customer paths.
    Graph diamond{{10,{10,{}, {30,20}, {}, {}}},
                  {20,{20,{10},{5},{},{}}}, {30,{30,{10},{5},{},{}}},
                  {5,{5,{20,30},{},{},{}}}, {40,{40,{}, {},{},{}}}};
    Simulation ordered(diamond,{});
    ordered.run({{5,"203.0.113.0/24",false},{5,"192.0.2.0/24",false},
                 {40,"192.0.2.0/24",false},{99,"192.0.2.0/24",false}});
    const auto& root=ordered.graph().at(10).routes;
    check(root.size()==2 && root[0].prefix=="192.0.2.0/24","sorted prefix lookup");
    check(root[0].asPath==vector<int>({20,5}),"topological tie-break");
    check(ordered.graph().at(99).routes.size()==1,"isolated announcement origin");
    // A long dependency chain exercises nonrecursive ordering without huge paths.
    Graph chain;
    for(int i=1;i<=10000;++i) {
        ASNode n{i,{},{},{},{}};
        if(i>1) n.providers.push_back(i-1);
        if(i<10000) n.customers.push_back(i+1);
        chain.emplace(i,std::move(n));
    }
    Simulation deep(std::move(chain),{}); deep.run({});
    check(deep.graph().size()==10000,"deep DAG ordering");
    std::cout<<"Policy tests passed\n"; return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<'\n'; return 1;}
