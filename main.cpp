#include "routeguard/engine.hpp"
#include "routeguard/io.hpp"
#include <filesystem>
#include <iostream>
#include <stdexcept>
int main(int argc, char** argv) try {
    if(argc!=5) {std::cerr<<"Usage: bgp_sim <topology> <announcements> <rov_asns> <output>\n"; return 2;}
    for(int i=1;i<=3;++i) {
        if(!std::filesystem::is_regular_file(argv[i])) throw std::runtime_error(std::string("Missing input: ")+argv[i]);
        if(std::filesystem::exists(argv[4]) && std::filesystem::equivalent(argv[i],argv[4])) throw std::runtime_error("Output must not overwrite input");
    }
    routeguard::Simulation sim(routeguard::readTopology(argv[1]),routeguard::readROV(argv[3]));
    auto anns=routeguard::readAnnouncements(argv[2]);
    std::cout<<"Graph loaded and validated. Announcements: "<<anns.size()<<'\n';
    sim.run(anns);
    routeguard::writeOutputCSV(argv[4],sim.graph());
    std::cout<<"Output written to "<<argv[4]<<'\n';
    return 0;
} catch(const std::exception& e) {std::cerr<<"Error: "<<e.what()<<'\n'; return 1;}
