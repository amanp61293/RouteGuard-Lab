#include "routeguard/engine.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <chrono>
#include <unordered_map>
namespace routeguard {
using namespace std;
bool containsASN(const Route& r,int asn) {return find(r.asPath.begin(),r.asPath.end(),asn)!=r.asPath.end();}
// A customer receives a provider route; providers and peers receive only self/customer routes.
bool canExport(const Route& r,int receivingRelationship) {return receivingRelationship==1 || ((receivingRelationship==2 || receivingRelationship==3) && (r.relationship==0 || r.relationship==3));}
static bool pathIsSmaller(const vector<int>& a, const vector<int>& b)
{
    for (size_t i = 0; i < a.size() && i < b.size(); i++)
    {
        if (a[i] < b[i])
        {
            return true;
        }
        if (a[i] > b[i])
        {
            return false;
        }
    }

    return false;
}

bool isBetterRoute(const Route& newRoute, const Route& oldRoute)
{
    if (newRoute.relationship > oldRoute.relationship)
    {
        return true;
    }
    if (newRoute.relationship < oldRoute.relationship)
    {
        return false;
    }

    if (newRoute.asPath.size() < oldRoute.asPath.size())
    {
        return true;
    }
    if (newRoute.asPath.size() > oldRoute.asPath.size())
    {
        return false;
    }

    if (pathIsSmaller(newRoute.asPath, oldRoute.asPath))
    {
        return true;
    }

    return false;
}

// Kahn ordering: providers precede customers. Reverse for uphill export.
// Unlike recursive DFS this also handles very deep provider/customer chains.
void Simulation::buildOrder() {
    unordered_map<int, size_t> remaining;
    remaining.reserve(graph_.size());
    order_.reserve(graph_.size());
    for (auto& [asn, node] : graph_) {
        remaining.emplace(asn, node.providers.size());
        if (node.providers.empty()) order_.push_back(&node);
    }
    for (size_t i=0; i<order_.size(); ++i) {
        for (int customer : order_[i]->customers) {
            auto& count=remaining.at(customer);
            if (count==0) throw runtime_error("Inconsistent provider-customer relationships");
            if (--count==0) order_.push_back(&graph_.at(customer));
        }
    }
    if (order_.size()!=graph_.size()) throw runtime_error("Cycle detected in provider-customer relationships");
}

// Sorted per-AS route vectors permit logarithmic prefix lookup without a
// separate hash table or extra storage per route. Materialize only winners.
static auto lookup(ASNode& node, const string& prefix) {
    return lower_bound(node.routes.begin(), node.routes.end(), prefix,
        [](const Route& r, const string& key){return r.prefix<key;});
}
void Simulation::offer(ASNode& target, const Route& source, int sender, int relationship) {
    if (target.asn==sender || containsASN(source,target.asn)) return;
    if (source.rovInvalid && rov_.contains(target.asn)) return;
    auto it=lookup(target,source.prefix);
    const bool exists=it!=target.routes.end() && it->prefix==source.prefix;
    const bool prepend=source.asPath.empty() || source.asPath.front()!=sender;
    if (exists) {
        if (it->relationship==0 || relationship<it->relationship) return;
        if (relationship==it->relationship) {
            const size_t length=source.asPath.size()+prepend;
            if (length>it->asPath.size()) return;
            if (length==it->asPath.size()) {
                // Compare the prospective path without allocating it.
                bool smaller=false;
                for(size_t i=0;i<length;++i) {
                    int value=prepend && i==0 ? sender : source.asPath[i-static_cast<size_t>(prepend)];
                    if(value!=it->asPath[i]) {smaller=value<it->asPath[i]; break;}
                }
                if(!smaller) return;
            }
        }
    }
    Route route{source.prefix,{},sender,relationship,source.rovInvalid};
    route.asPath.reserve(source.asPath.size()+prepend);
    if(prepend) route.asPath.push_back(sender);
    route.asPath.insert(route.asPath.end(),source.asPath.begin(),source.asPath.end());
    if(exists) *it=std::move(route);
    else target.routes.insert(it,std::move(route));
}
void Simulation::propagate(bool upward) {
    const int relationship=upward?3:1;
    for(size_t i=0;i<order_.size();++i) {
        const ASNode& node=*order_[upward?order_.size()-1-i:i];
        const auto& neighbors=upward?node.providers:node.customers;
        for(int asn:neighbors) {
            auto& target=graph_.at(asn);
            for(const auto& route:node.routes)
                if(canExport(route,relationship)) offer(target,route,node.asn,relationship);
        }
    }
}
void Simulation::propagateToPeers() {
    // A peer-learned route cannot replace a self/customer route and cannot
    // itself be exported to another peer. Immediate updates are equivalent
    // to staged updates under these static export and selection policies.
    for(const auto& [asn,node]:graph_) {
        for(int peer:node.peers) {
            auto& target=graph_.at(peer);
            for(const auto& route:node.routes)
                if(canExport(route,2)) offer(target,route,asn,2);
        }
    }
}
Simulation::Simulation(Graph graph, ROVSet rov):graph_(std::move(graph)),rov_(std::move(rov)) {
    buildOrder();
}
void Simulation::run(const vector<Announcement>& announcements) {
    if(ran_) throw logic_error("Simulation instances are single-use");
    ran_=true;
    for(const auto& a:announcements) {
        auto [pos, inserted]=graph_.try_emplace(a.originASN,ASNode{a.originASN,{},{},{},{}});
        auto& node=pos->second;
        if(inserted) order_.push_back(&node); // isolated origin
        auto it=lookup(node,a.prefix);
        if(it==node.routes.end() || it->prefix!=a.prefix)
            node.routes.insert(it,Route{a.prefix,{a.originASN},a.originASN,0,a.rovInvalid});
        else if(it->rovInvalid!=a.rovInvalid) throw runtime_error("Conflicting origin announcements");
    }
    using Clock=chrono::steady_clock;
    auto start=Clock::now();
    propagate(true);
    auto up=Clock::now();
    propagateToPeers();
    auto peer=Clock::now();
    propagate(false);
    auto down=Clock::now();
    timings_={chrono::duration<double>(up-start).count(),chrono::duration<double>(peer-up).count(),chrono::duration<double>(down-peer).count()};
}
}
