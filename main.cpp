#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <unordered_set>
#include <filesystem>
#include <stdexcept>

using namespace std;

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

unordered_set<int> rovASNs;
vector<Announcement> anns;

void addNodeIfMissing(map<int, ASNode> &graph, int asn)
{
    if (graph.find(asn) == graph.end())
    {
        ASNode node;
        node.asn = asn;
        graph[asn] = node;
    }
}

void readGraphFile(string filename, map<int, ASNode> &graph)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        throw runtime_error("Could not open file: " + filename);
    }

    string line;

    while (getline(file, line))
    {
        if (line.length() == 0)
        {
            continue;
        }

        if (line[0] == '#')
        {
            continue;
        }

        int firstBar = line.find('|');
        int secondBar = line.find('|', firstBar + 1);
        int thirdBar = line.find('|', secondBar + 1);

        string asn1Text = line.substr(0, firstBar);
        string asn2Text = line.substr(firstBar + 1, secondBar - firstBar - 1);
        string relationshipText = line.substr(secondBar + 1, thirdBar - secondBar - 1);

        int asn1 = stoi(asn1Text);
        int asn2 = stoi(asn2Text);
        int relationship = stoi(relationshipText);

        addNodeIfMissing(graph, asn1);
        addNodeIfMissing(graph, asn2);

        if (relationship == 0)
        {
            graph[asn1].peers.push_back(asn2);
            graph[asn2].peers.push_back(asn1);
        }
        else if (relationship == -1)
        {
            graph[asn1].customers.push_back(asn2);
            graph[asn2].providers.push_back(asn1);
        }
    }

    file.close();
}

bool hasCycleDFS(int asn, map<int, ASNode> &graph,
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

bool hasProviderCustomerCycle(map<int, ASNode> &graph)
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

void readAnnouncements(string filename, vector<Announcement> &anns)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        throw runtime_error("Could not open file: " + filename);
    }

    string line;

    getline(file, line); // skip header

    while (getline(file, line))
    {
        if (line.length() == 0)
        {
            continue;
        }

        int firstComma = line.find(',');
        int secondComma = line.find(',', firstComma + 1);

        string asnText = line.substr(0, firstComma);
        string prefixText = line.substr(firstComma + 1, secondComma - firstComma - 1);
        string rovText = line.substr(secondComma + 1);
        if (rovText.length() > 0 && rovText[rovText.length() - 1] == '\r')
        {
            rovText.pop_back();
        }

        Announcement a;
        a.originASN = stoi(asnText);
        a.prefix = prefixText;

        if (rovText == "True")
        {
            a.rovInvalid = true;
        }
        else
        {
            a.rovInvalid = false;
        }

        anns.push_back(a);
    }

    file.close();
}

void addOriginalAnnouncements(map<int, ASNode> &graph, vector<Announcement> &anns)
{
    for (Announcement a : anns)
    {
        addNodeIfMissing(graph, a.originASN);

        Route r;
        r.prefix = a.prefix;
        r.asPath.push_back(a.originASN);
        r.nextHop = a.originASN;
        r.relationship = 0;
        r.rovInvalid = a.rovInvalid;

        graph[a.originASN].routes.push_back(r);
    }
}

bool pathIsSmaller(vector<int> a, vector<int> b)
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

bool isBetterRoute(Route newRoute, Route oldRoute)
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

bool addOrUpdateRoute(ASNode &node, Route newRoute)
{
    // If this AS uses ROV and route is invalid → drop it
    if (rovASNs.count(node.asn) && newRoute.rovInvalid)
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

bool propagateToProviders(map<int, ASNode> &graph)
{
    bool changed = false;

    for (auto &pair : graph)
    {
        int currentASN = pair.first;
        ASNode &node = pair.second;

        for (Route r : node.routes)
        {
            // Only export customer or self routes to providers

            for (int provider : node.providers)
            {
                Route newRoute = r;

                if (newRoute.asPath.size() == 0 || newRoute.asPath[0] != currentASN)
                {
                    newRoute.asPath.insert(newRoute.asPath.begin(), currentASN);
                }
                newRoute.nextHop = currentASN;
                newRoute.relationship = 3;

                if (addOrUpdateRoute(graph[provider], newRoute))
                {
                    changed = true;
                }
            }
        }
    }

    return changed;
}

bool propagateToPeers(map<int, ASNode> &graph)
{
    bool changed = false;

    // We will collect updates first (important to avoid chaining in same round)
    map<int, vector<Route>> updates;

    for (auto &pair : graph)
    {
        int currentASN = pair.first;
        ASNode &node = pair.second;

        for (Route r : node.routes)
        {
            // Only export customer or self routes to peers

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
            if (addOrUpdateRoute(graph[targetASN], r))
            {
                changed = true;
            }
        }
    }

    return changed;
}

bool propagateToCustomers(map<int, ASNode> &graph)
{
    bool changed = false;

    for (auto &pair : graph)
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
                newRoute.relationship = 1; // customer route

                if (addOrUpdateRoute(graph[customer], newRoute))
                {
                    changed = true;
                }
            }
        }
    }

    return changed;
}

void writeOutputCSV(string filename, map<int, ASNode> &graph)
{
    ofstream file(filename);

    if (!file.is_open())
    {
        throw runtime_error("Could not create file: " + filename);
    }

    file << "asn,prefix,as_path\n";

    for (auto &pair : graph)
    {
        int asn = pair.first;
        ASNode &node = pair.second;

        for (Route r : node.routes)
        {
            file << asn << ",";
            file << r.prefix << ",";
            file << "\"(";

            file << asn;

            if (r.asPath.size() == 1 && r.asPath[0] == asn)
            {
                file << ",";
            }

            for (size_t i = 0; i < r.asPath.size(); i++)
            {
                if (r.asPath[i] != asn)
                {
                    file << ", " << r.asPath[i];
                }
            }

            file << ")\"";
            file << "\n";
        }
    }

    file.close();
}

void loadROVASNs(string filename, unordered_set<int> &rovASNs)
{
    ifstream file(filename);
    int asn;

    while (file >> asn)
    {
        rovASNs.insert(asn);
    }
}

int main(int argc, char** argv)
try
{
    if (argc != 5) {
        cerr << "Usage: bgp_sim <topology> <announcements> <rov_asns> <output>\n";
        return 2;
    }
    for (int i = 1; i <= 3; ++i) {
        if (!filesystem::is_regular_file(argv[i])) throw runtime_error(string("Missing input: ") + argv[i]);
        if (filesystem::exists(argv[4]) && filesystem::equivalent(argv[i], argv[4])) throw runtime_error("Output must not overwrite input");
    }

    map<int, ASNode> graph;
    vector<Announcement> anns;

    readGraphFile(argv[1], graph);
    cout << "Graph loaded." << endl;

    if (hasProviderCustomerCycle(graph))
    {
        cout << "Cycle detected in provider-customer relationships!" << endl;
        return 1;
    }

    cout << "No provider-customer cycle detected." << endl;

    loadROVASNs(argv[3], rovASNs);
    readAnnouncements(argv[2], anns);

    cout << "Number of announcements: " << anns.size() << endl;

    addOriginalAnnouncements(graph, anns);
    cout << "Original announcements added to graph." << endl;

    bool changed = true;

    while (changed)
    {
        changed = propagateToProviders(graph);
    }

    cout << "Full upward propagation done." << endl;

    propagateToPeers(graph);
    cout << "Peer propagation done." << endl;

    changed = true;

    while (changed)
    {
        changed = propagateToCustomers(graph);
    }

    cout << "Downward customer propagation done." << endl;

    writeOutputCSV(argv[4], graph);
    cout << "Output written to " << argv[4] << endl;
    return 0;
}
catch (const exception& error)
{
    cerr << "Error: " << error.what() << '\n';
    return 1;
}
