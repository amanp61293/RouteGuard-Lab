#include "routeguard/engine.hpp"
#include "routeguard/io.hpp"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <chrono>
int main(int argc, char** argv) try {
    if(argc!=5) {std::cerr<<"Usage: bgp_sim <topology> <announcements> <rov_asns> <output>\n"; return 2;}
    for(int i=1;i<=3;++i) {
        if(!std::filesystem::is_regular_file(argv[i])) throw std::runtime_error(std::string("Missing input: ")+argv[i]);
        if(std::filesystem::exists(argv[4]) && std::filesystem::equivalent(argv[i],argv[4])) throw std::runtime_error("Output must not overwrite input");
    }
    using Clock=std::chrono::steady_clock;
    auto start=Clock::now();
    routeguard::Simulation sim(routeguard::readTopology(argv[1]),routeguard::readROV(argv[3]));
    auto anns=routeguard::readAnnouncements(argv[2]);
    std::cout<<"Graph loaded and validated. Announcements: "<<anns.size()<<'\n';
    auto loaded=Clock::now();
    sim.run(anns);
    auto simulated=Clock::now();
    routeguard::writeOutputCSV(argv[4],sim.graph());
    auto written=Clock::now();
    const auto& t=sim.timings();
    std::cout<<"Stages (seconds): load="<<std::chrono::duration<double>(loaded-start).count()
             <<" upward="<<t.upward<<" peer="<<t.peer<<" downward="<<t.downward
             <<" CSV="<<std::chrono::duration<double>(written-simulated).count()<<'\n';
    std::cout<<"Output written to "<<argv[4]<<'\n';
    return 0;
} catch(const std::exception& e) {std::cerr<<"Error: "<<e.what()<<'\n'; return 1;}
