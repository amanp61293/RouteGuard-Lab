#pragma once
#include "routeguard/model.hpp"
namespace routeguard {
Graph readTopology(const string&);
vector<Announcement> readAnnouncements(const string&);
ROVSet readROV(const string&);
void writeOutputCSV(const string&, const Graph&);
}
