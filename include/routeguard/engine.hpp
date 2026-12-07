#pragma once
#include "routeguard/model.hpp"
namespace routeguard {
bool isBetterRoute(const Route&, const Route&);
bool canExport(const Route&, int receivingRelationship);
bool containsASN(const Route&, int);
class Simulation {
public:
    Simulation(Graph graph, ROVSet rov);
    void run(const vector<Announcement>& announcements);
    const Graph& graph() const noexcept {return graph_;}
private:
    Graph graph_;
    ROVSet rov_;
    bool ran_=false;
    bool addOrUpdateRoute(ASNode&, Route);
    bool propagateToProviders();
    bool propagateToPeers();
    bool propagateToCustomers();
};
}
