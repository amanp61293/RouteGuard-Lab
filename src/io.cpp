#include "routeguard/io.hpp"
#include <fstream>
#include <stdexcept>
#include <charconv>
namespace routeguard {
using namespace std;
static string trim(string s) {
    auto a=s.find_first_not_of(" \t\r\n"); if(a==string::npos) return {};
    return s.substr(a,s.find_last_not_of(" \t\r\n")-a+1);
}
static int number(const string& text) {
    auto s=trim(text); int value{}; auto [end,ec]=from_chars(s.data(),s.data()+s.size(),value);
    if(ec!=errc{} || end!=s.data()+s.size()) throw runtime_error("Invalid integer: "+text);
    return value;
}
static int asn(const string& s) {int n=number(s); if(n<=0) throw runtime_error("ASN must be positive"); return n;}
static vector<string> split(const string& s,char sep) {
    vector<string> out; size_t start=0;
    for (;;) {auto end=s.find(sep,start); out.push_back(trim(s.substr(start,end-start))); if(end==string::npos) return out; start=end+1;}
}
static ifstream openInput(const string& filename) {ifstream f(filename); if(!f) throw runtime_error("Could not open file: "+filename); return f;}
static void validatePrefix(const string& prefix) {
    auto parts=split(prefix,'/'); if(parts.size()!=2) throw runtime_error("Expected IPv4 CIDR: "+prefix);
    auto octets=split(parts[0],'.'); int bits=number(parts[1]);
    if(octets.size()!=4 || bits<0 || bits>32) throw runtime_error("Invalid IPv4 CIDR: "+prefix);
    for(const auto& octet:octets) {int n=number(octet); if(n<0 || n>255) throw runtime_error("Invalid IPv4 CIDR: "+prefix);}
}
Graph readTopology(const string& filename) {
    auto f=openInput(filename); Graph graph; string line; size_t row=0;
    while(getline(f,line)) {++row; line=trim(line); if(line.empty() || line[0]=='#') continue;
        try {
            auto v=split(line,'|'); if(v.size()<3 || v.size()>4) throw runtime_error("Expected 3 or 4 topology fields");
            int a=asn(v[0]), b=asn(v[1]), rel=number(v[2]);
            if(a==b || (rel!=0 && rel!=-1)) throw runtime_error("Invalid relationship");
            auto& x=graph.try_emplace(a,ASNode{a,{},{},{},{}}).first->second;
            auto& y=graph.try_emplace(b,ASNode{b,{},{},{},{}}).first->second;
            if(rel==0) {x.peers.push_back(b); y.peers.push_back(a);} else {x.customers.push_back(b); y.providers.push_back(a);}
        } catch(const exception& e) {throw runtime_error(filename+":"+to_string(row)+": "+e.what());}
    }
    if(f.bad() || graph.empty()) throw runtime_error("Unreadable or empty topology: "+filename);
    return graph;
}
vector<Announcement> readAnnouncements(const string& filename) {
    auto f=openInput(filename); vector<Announcement> out; string line; size_t row=1;
    if(!getline(f,line) || trim(line)!="seed_asn,prefix,rov_invalid") throw runtime_error("Invalid announcement header: "+filename);
    while(getline(f,line)) {++row; if(trim(line).empty()) continue;
        try {auto v=split(line,','); if(v.size()!=3 || (v[2]!="True" && v[2]!="False")) throw runtime_error("Expected ASN,prefix,True/False");
            validatePrefix(v[1]); out.push_back({asn(v[0]),v[1],v[2]=="True"});
        } catch(const exception& e) {throw runtime_error(filename+":"+to_string(row)+": "+e.what());}
    }
    if(f.bad()) throw runtime_error("Failed reading: "+filename);
    return out;
}
ROVSet readROV(const string& filename) {
    auto f=openInput(filename); ROVSet out; string token;
    while(f>>token) out.insert(asn(token));
    if(f.bad()) throw runtime_error("Failed reading: "+filename);
    return out;
}
void writeOutputCSV(const string& filename, const Graph& graph)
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
        const ASNode &node = pair.second;

        for (const Route& r : node.routes)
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
    if (!file) throw runtime_error("Failed writing output: " + filename);
}

}
