#include "routeguard/engine.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>
namespace routeguard {
using namespace std;
bool containsASN(const Route& r,int asn) {return find(r.asPath.begin(),r.asPath.end(),asn)!=r.asPath.end();}
// A customer receives a provider route; providers and peers receive only self/customer routes.
bool canExport(const Route& r,int receivingRelationship) {return receivingRelationship==1 || ((receivingRelationship==2 || receivingRelationship==3) && (r.relationship==0 || r.relationship==3));}
static bool hasCycleDFS(int asn, Graph &graph,
                 map<int, bool> &visited,
                 map<int, bool> &inStack)
{

    visited[asn] = true;
    inStack[asn] = true;

    for (int customer : graph[asn].customers)
    {
        if (!visited[customer])
        {
            if (hasCycleDFS(customer, graph, visited, inStack))
            {
                return true;
            }
        }
        else if (inStack[customer])
        {
            return true;
        }
    }

    inStack[asn] = false;
    return false;
}

static bool hasProviderCustomerCycle(Graph &graph)
{
    map<int, bool> visited;
    map<int, bool> inStack;

    for (auto &pair : graph)
    {
        int asn = pair.first;

        if (!visited[asn])
        {
            if (hasCycleDFS(asn, graph, visited, inStack))
            {
                return true;
            }
        }
    }

    return false;
}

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

bool Simulation::addOrUpdateRoute(ASNode &node, Route newRoute)
{
    if (containsASN(newRoute, node.asn)) return false;
    // If this AS uses ROV and route is invalid → drop it
    if (rov_.count(node.asn) && newRoute.rovInvalid)
    {
        return false;
    }
    for (size_t i = 0; i < node.routes.size(); i++)
    {
        if (node.routes[i].prefix == newRoute.prefix)
        {
            // Do not replace original route at the origin AS
            if (node.routes[i].relationship == 0)
            {
                return false;
            }

            if (isBetterRoute(newRoute, node.routes[i]))
            {
                node.routes[i] = newRoute;
                return true;
            }
            return false;
        }
    }

    node.routes.push_back(newRoute);
    return true;
}

bool Simulation::propagateToProviders()
{
    bool changed = false;

    for (auto &pair : graph_)
    {
        int currentASN = pair.first;
        ASNode &node = pair.second;

        for (Route r : node.routes)
        {
            if (!canExport(r, 3)) continue;

            for (int provider : node.providers)
            {
                Route newRoute = r;

                if (newRoute.asPath.size() == 0 || newRoute.asPath[0] != currentASN)
                {
                    newRoute.asPath.insert(newRoute.asPath.begin(), currentASN);
                }
                newRoute.nextHop = currentASN;
                newRoute.relationship = 3;

                if (addOrUpdateRoute(graph_.at(provider), newRoute))
                {
                    changed = true;
                }
            }
        }
    }

    return changed;
}

bool Simulation::propagateToPeers()
{
    bool changed = false;

    // We will collect updates first (important to avoid chaining in same round)
    map<int, vector<Route>> updates;

    for (auto &pair : graph_)
    {
        int currentASN = pair.first;
        ASNode &node = pair.second;

        for (Route r : node.routes)
        {
            if (!canExport(r, 2)) continue;

            for (int peer : node.peers)
            {
                Route newRoute = r;

                // prepend current ASN
                if (newRoute.asPath.size() == 0 || newRoute.asPath[0] != currentASN)
                {
                    newRoute.asPath.insert(newRoute.asPath.begin(), currentASN);
                }

                newRoute.nextHop = currentASN;
                newRoute.relationship = 2; // peer

                updates[peer].push_back(newRoute);
            }
        }
    }

    // Now apply updates (this prevents multi-hop peer propagation)
    for (auto &pair : updates)
    {
        int targetASN = pair.first;

        for (Route r : pair.second)
        {
            if (addOrUpdateRoute(graph_.at(targetASN), r))
            {
                changed = true;
            }
        }
    }

    return changed;
}

bool Simulation::propagateToCustomers()
{
    bool changed = false;

    for (auto &pair : graph_)
    {
        int currentASN = pair.first;
        ASNode &node = pair.second;

        for (Route r : node.routes)
        {
            for (int customer : node.customers)
            {
                Route newRoute = r;

                if (newRoute.asPath.size() == 0 || newRoute.asPath[0] != currentASN)
                {
                    newRoute.asPath.insert(newRoute.asPath.begin(), currentASN);
                }
                newRoute.nextHop = currentASN;
                newRoute.relationship = 1; // learned from provider

                if (addOrUpdateRoute(graph_.at(customer), newRoute))
                {
                    changed = true;
                }
            }
        }
    }

    return changed;
}

Simulation::Simulation(Graph graph, ROVSet rov):graph_(std::move(graph)),rov_(std::move(rov)) {
    if(hasProviderCustomerCycle(graph_)) throw runtime_error("Cycle detected in provider-customer relationships");
}
void Simulation::run(const vector<Announcement>& announcements) {
    if(ran_) throw logic_error("Simulation instances are single-use");
    ran_=true;
    for(const auto& a:announcements) {
        auto& node=graph_.try_emplace(a.originASN,ASNode{a.originASN,{},{},{},{}}).first->second;
        Route r{a.prefix,{a.originASN},a.originASN,0,a.rovInvalid};
        auto it=find_if(node.routes.begin(),node.routes.end(),[&](const Route& old){return old.prefix==a.prefix;});
        if(it==node.routes.end()) node.routes.push_back(std::move(r));
        else if(it->rovInvalid!=a.rovInvalid) throw runtime_error("Conflicting origin announcements");
    }
    while(propagateToProviders()) {}
    propagateToPeers();
    while(propagateToCustomers()) {}
}
}
