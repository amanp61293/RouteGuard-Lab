// Offline snapshot generator for the portfolio. No live routing interaction.
#include "routeguard/engine.hpp"
#include "routeguard/resilience.hpp"
#include <iostream>
#include <iomanip>
using namespace routeguard;
using std::cout;
void link(Graph& g,int p,int c){g.at(p).customers.push_back(c);g.at(c).providers.push_back(p);}
Graph nodes(int n){Graph g;for(int i=1;i<=n;++i)g.emplace(i,ASNode{i,{},{},{},{}});return g;}
void path(const vector<int>& p){cout<<"[";bool first=true;for(int as:p){if(!first)cout<<",";first=false;cout<<as;}cout<<"]";}
void snapshot(const Graph& base,const Graph& g,const ROVSet& rov,int origin){
    bool first=true;cout<<"[";
    for(auto& [asn,n]:base){(void)n;if(!first)cout<<",";first=false;
        cout<<"{\"asn\":"<<asn<<",\"rov\":"<<(rov.contains(asn)?"true":"false");
        auto it=g.find(asn); const Route* r=it==g.end()?nullptr:longestMatch(it->second,parseAddress("192.0.2.1"));
        cout<<",\"state\":\""<<(it==g.end()?"failed":!r?"unreachable":r->rovInvalid?"invalid":r->asPath.back()==origin?"legitimate":"other")<<"\",\"path\":";
        vector<int> p;if(r){p=r->asPath;if(p.empty()||p.front()!=asn)p.insert(p.begin(),asn);}path(p);cout<<"}";
    }cout<<"]";
}
int main(){
    auto g=nodes(4);link(g,1,2);link(g,1,3);link(g,2,4);link(g,3,4);
    vector<Announcement> a{{1,"192.0.2.0/24",false}};
    Simulation baseline(g,{});baseline.enableTrace(4,a[0].prefix);baseline.run(a);
    cout<<"{\"resilience\":[";
    vector<Outage> outages{{},{{2},{}},{{2,3},{}},{{},{{2,4}}}};
    for(size_t i=0;i<outages.size();++i){
        if(i)cout<<",";auto after=applyOutage(g,outages[i]);Simulation sim(after,{});sim.run(a);
        auto m=compareConnectivity(baseline.graph(),sim.graph(),parseAddress("192.0.2.1"),1);
        cout<<"{\"score\":"<<m.score<<",\"retained\":"<<m.retained<<",\"lost\":"<<m.lost<<",\"changed\":"<<m.changedPaths<<",\"failed\":"<<m.failed<<",\"nodes\":";
        snapshot(g,sim.graph(),{},1);cout<<"}";
    }cout<<"],\"decisions\":[";
    bool first=true;for(auto& d:baseline.decisions()){if(!first)cout<<",";first=false;cout<<"{\"sender\":"<<d.sender<<",\"reason\":"<<std::quoted(d.reason)<<",\"accepted\":"<<(d.accepted?"true":"false")<<",\"path\":";path(d.path);cout<<"}";}
    cout<<"],\"security\":[";
    auto h=nodes(6);link(h,1,2);link(h,1,3);link(h,2,4);link(h,3,5);link(h,3,6);
    vector<ROA> roas{{Prefix::parse("192.0.2.0/24"),24,4}};
    auto p=Prefix::parse("192.0.2.0/24"),q=Prefix::parse("192.0.2.0/25");
    vector<Announcement> anns{{4,p.text(),validateOrigin(p,4,roas)==Validation::invalid},{5,q.text(),validateOrigin(q,5,roas)==Validation::invalid}};
    first=true;for(unsigned percent:{0u,25u,50u,75u,100u}){
        if(!first)cout<<",";first=false;auto rov=adoption(h,percent,42);Simulation sim(h,rov);sim.run(anns);
        auto m=measureImpact(sim.graph(),parseAddress("192.0.2.1"),4);
        cout<<"{\"percent\":"<<percent<<",\"adopters\":"<<rov.size()<<",\"legitimate\":"<<m.legitimate<<",\"invalid\":"<<m.invalid<<",\"other\":"<<m.other<<",\"unreachable\":"<<m.unreachable<<",\"nodes\":";
        snapshot(h,sim.graph(),rov,4);cout<<"}";
    }cout<<"]}\n";
}
