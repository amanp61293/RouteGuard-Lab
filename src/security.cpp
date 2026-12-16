#include "routeguard/security.hpp"
#include <algorithm>
#include <charconv>
#include <random>
#include <stdexcept>
namespace routeguard {
static unsigned number(const string& s, unsigned max) {
    unsigned n=0; auto [p,e]=std::from_chars(s.data(),s.data()+s.size(),n);
    if(e!=std::errc{} || p!=s.data()+s.size() || n>max) throw std::runtime_error("Invalid numeric field: "+s);
    return n;
}
static std::uint32_t mask(unsigned n) { if(n>32) throw std::runtime_error("Invalid prefix length"); return n==0?0:UINT32_MAX<<(32-n); }
std::uint32_t parseAddress(const string& s) {
    std::uint32_t result=0; size_t start=0;
    for(unsigned i=0;i<4;++i) {
        auto end=s.find('.',start);
        if((i==3)!=(end==string::npos)) throw std::runtime_error("Invalid IPv4 address: "+s);
        result=(result<<8)|number(s.substr(start,end==string::npos?end:end-start),255);
        if(end!=string::npos) start=end+1;
    } return result;
}
Prefix Prefix::parse(const string& s) {
    auto slash=s.find('/'); if(slash==string::npos) throw std::runtime_error("Missing CIDR length");
    auto n=number(s.substr(slash+1),32); return {parseAddress(s.substr(0,slash))&mask(n),n};
}
bool Prefix::contains(std::uint32_t addr) const {return (addr&mask(length))==network;}
string Prefix::text() const {return std::to_string(network>>24)+"."+std::to_string((network>>16)&255)+"."+std::to_string((network>>8)&255)+"."+std::to_string(network&255)+"/"+std::to_string(length);}
Validation validateOrigin(const Prefix& p,int origin,const vector<ROA>& roas) {
    bool covered=false, valid=false;
    for(const auto& r:roas) {
        if(r.maxLength<r.prefix.length || r.maxLength>32 || r.origin<=0) throw std::runtime_error("Invalid ROA record");
        if(r.prefix.length<=p.length && r.prefix.contains(p.network)) {covered=true; if(r.origin==origin && p.length<=r.maxLength) valid=true;}
    } return valid?Validation::valid:covered?Validation::invalid:Validation::notFound;
}
const Route* longestMatch(const ASNode& node,std::uint32_t address) {
    const Route* best=nullptr; unsigned length=0;
    for(const auto& r:node.routes) {auto p=Prefix::parse(r.prefix); if(p.contains(address)&&(!best||p.length>length)) {best=&r;length=p.length;}}
    return best;
}
Impact measureImpact(const Graph& graph,std::uint32_t address,int legitimateOrigin) {
    Impact result;
    for(const auto& [asn,node]:graph) {
        (void)asn; auto r=longestMatch(node,address);
        if(!r||r->asPath.empty()) ++result.unreachable;
        else if(r->rovInvalid) ++result.invalid;
        else if(r->asPath.back()==legitimateOrigin) ++result.legitimate;
        else ++result.other;
    } return result;
}
ROVSet adoption(const Graph& graph,unsigned percent,std::uint32_t seed) {
    if(percent>100) throw std::runtime_error("Adoption must be 0–100 percent");
    std::mt19937 rng(seed); vector<std::pair<std::uint32_t,int>> ranking;
    for(const auto& [asn,node]:graph) {(void)node; ranking.emplace_back(rng(),asn);}
    std::sort(ranking.begin(),ranking.end()); ROVSet result;
    const auto count=ranking.size()*percent/100;
    for(size_t i=0;i<count;++i) result.insert(ranking[i].second);
    return result;
}
}
