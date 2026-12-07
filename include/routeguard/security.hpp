#pragma once
#include "routeguard/model.hpp"
#include <cstdint>
namespace routeguard {
struct Prefix {
    std::uint32_t network;
    unsigned length;
    static Prefix parse(const string&);
    bool contains(std::uint32_t address) const;
    string text() const;
};
std::uint32_t parseAddress(const string&);
enum class Validation { valid, invalid, notFound };
struct ROA { Prefix prefix; unsigned maxLength; int origin; };
Validation validateOrigin(const Prefix&, int origin, const vector<ROA>&);
const Route* longestMatch(const ASNode&, std::uint32_t address);
struct Impact { size_t legitimate=0, invalid=0, other=0, unreachable=0; };
Impact measureImpact(const Graph&, std::uint32_t address, int legitimateOrigin);
// Deterministic nested adoption sets, using a seeded ranking of eligible ASes.
ROVSet adoption(const Graph&, unsigned percent, std::uint32_t seed);
}
