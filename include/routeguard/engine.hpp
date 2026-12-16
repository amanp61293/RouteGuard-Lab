#pragma once
#include "routeguard/model.hpp"
namespace routeguard {
bool isBetterRoute(const Route&, const Route&);
bool canExport(const Route&, int receivingRelationship);
bool containsASN(const Route&, int);
class Simulation {
public:
    Simulation(Graph graph, ROVSet rov);
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;
    Simulation(Simulation&&) = delete;
    Simulation& operator=(Simulation&&) = delete;
    void run(const vector<Announcement>& announcements);
    const Graph& graph() const noexcept {return graph_;}
private:
    Graph graph_;
    ROVSet rov_;
    bool ran_=false;
    vector<ASNode*> order_;
    void buildOrder();
    void offer(ASNode& target, const Route& source, int sender, int relationship);
    void propagate(bool upward);
    void propagateToPeers();
public:
    struct Timings { double upward=0, peer=0, downward=0; };
    const Timings& timings() const noexcept { return timings_; }
private:
    Timings timings_;
};
}
