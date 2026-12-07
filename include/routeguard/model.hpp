#pragma once
#include <string>
#include <vector>
#include <map>
#include <unordered_set>
namespace routeguard {
using std::string; using std::vector;
struct Announcement
{
    int originASN;
    string prefix;
    bool rovInvalid;
};

struct Route
{
    string prefix;
    vector<int> asPath;
    int nextHop;
    int relationship; // 3 = customer, 2 = peer, 1 = provider, 0 = self
    bool rovInvalid;
};

struct ASNode
{
    int asn;
    vector<int> providers;
    vector<int> customers;
    vector<int> peers;
    vector<Route> routes;
};

using Graph=std::map<int,ASNode>; using ROVSet=std::unordered_set<int>;
}
