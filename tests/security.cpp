#include "routeguard/security.hpp"
#include "routeguard/engine.hpp"
#include <stdexcept>
#include <iostream>
using namespace routeguard;
static void check(bool b){if(!b) throw std::runtime_error("security assertion failed");}
int main(){
    auto p=Prefix::parse("192.0.2.123/24"); check(p.text()=="192.0.2.0/24");
    check(Prefix::parse("0.0.0.0/0").contains(UINT32_MAX));
    check(Prefix::parse("192.0.2.1/32").contains(parseAddress("192.0.2.1")));
    bool threw=false;try{Prefix::parse("256.0.0.0/24");}catch(...){threw=true;}check(threw);
    vector<ROA> roas{{p,25,1},{p,24,2}};
    check(validateOrigin(p,1,roas)==Validation::valid);
    check(validateOrigin(p,2,roas)==Validation::valid);
    check(validateOrigin(p,3,roas)==Validation::invalid);
    check(validateOrigin(Prefix::parse("192.0.2.0/26"),1,roas)==Validation::invalid);
    check(validateOrigin(Prefix::parse("198.51.100.0/24"),1,roas)==Validation::notFound);
    ASNode node{3,{},{},{},{{p.text(),{1},1,1,false},{"192.0.2.0/25",{2},2,1,true}}};
    check(longestMatch(node,parseAddress("192.0.2.1"))->rovInvalid);
    check(!longestMatch(node,parseAddress("192.0.2.200"))->rovInvalid);
    check(!longestMatch(node,parseAddress("203.0.113.1")));
    Graph g{{3,node}};auto m=measureImpact(g,parseAddress("192.0.2.1"),1);check(m.invalid==1);
    Graph topology{{1,{1,{},{2,3},{},{}}},{2,{2,{1},{},{},{}}},{3,{3,{1},{},{},{}}}};
    vector<Announcement> anns{{2,p.text(),false},{3,"192.0.2.0/25",true}};
    Simulation unprotected(topology,{});unprotected.run(anns);
    Simulation protectedSim(topology,{1});protectedSim.run(anns);
    check(longestMatch(unprotected.graph().at(1),parseAddress("192.0.2.1"))->rovInvalid);
    check(!longestMatch(protectedSim.graph().at(1),parseAddress("192.0.2.1"))->rovInvalid);
    auto a=adoption(topology,50,42),b=adoption(topology,100,42);check(a.size()==1&&b.size()==3&&b.contains(*a.begin()));check(a==adoption(topology,50,42));
    std::cout<<"Security checks passed\n";
}
