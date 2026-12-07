#include "routeguard/security.hpp"
#include "routeguard/engine.hpp"
#include <iostream>
#include <stdexcept>
using namespace routeguard;
// Self-contained synthetic educational network. No live network interaction.
int main(int argc,char** argv) try {
    if(argc!=1) throw std::runtime_error("Usage: bgp_security_demo");
    (void)argv;
    Graph g;
    for(int i=1;i<=6;++i) g.emplace(i,ASNode{i,{},{},{},{}});
    auto link=[&](int provider,int customer){g.at(provider).customers.push_back(customer);g.at(customer).providers.push_back(provider);};
    link(1,2);link(1,3);link(2,4);link(3,5);link(3,6);
    const vector<ROA> roas{{Prefix::parse("192.0.2.0/24"),24,4}};
    const auto prefix=Prefix::parse("192.0.2.0/24");
    const auto narrower=Prefix::parse("192.0.2.0/25");
    const vector<Announcement> anns{{4,prefix.text(),validateOrigin(prefix,4,roas)==Validation::invalid},
        {5,narrower.text(),validateOrigin(narrower,5,roas)==Validation::invalid}};
    std::cout<<"adoption_percent,rov_as_count,legitimate,invalid,other,unreachable\n";
    for(unsigned percent:{0u,25u,50u,75u,100u}) {
        auto rov=adoption(g,percent,42); auto count=rov.size();
        Simulation sim(g,std::move(rov));sim.run(anns);
        auto m=measureImpact(sim.graph(),parseAddress("192.0.2.1"),4);
        std::cout<<percent<<','<<count<<','<<m.legitimate<<','<<m.invalid<<','<<m.other<<','<<m.unreachable<<'\n';
    }
    return 0;
} catch(const std::exception& e) {std::cerr<<e.what()<<'\n';return 1;}
