#include "refine.h"

#include <bit>
#include <ranges>

static bool TryAugment(uint8_t src, const std::vector<uint64_t>& domains, std::vector<uint8_t>& matchedSrc, uint64_t& visited)
{
    uint64_t candidates = domains[src] & ~visited;
    while (candidates)
    {
        uint8_t dst = std::countr_zero(candidates);
        candidates &= candidates - 1;
        visited |= (1ULL << dst);

        uint8_t existingSrc = matchedSrc[dst];
        if (existingSrc == 255 || TryAugment(existingSrc, domains, matchedSrc, visited))
        {
            matchedSrc[dst] = src;
            return true;
        }
    }
    return false;
}

void Visit(uint8_t v, const std::vector<uint64_t>& outAdj, uint64_t& visited, std::vector<uint8_t>& L)
{
    if ((visited >> v) & 1ULL) return;

    visited |= 1ULL << v;
    uint64_t allOut = outAdj[v];
    while (allOut)
    {
        uint64_t out = std::countr_zero(allOut);
        allOut &= allOut - 1;
        Visit(out, outAdj, visited, L);
    }
        
    L.push_back(v);
}

void Assign(uint8_t u, uint8_t idx, const std::vector<uint64_t>& inAdj, std::vector<uint8_t>& sccIdxs)
{
    if (sccIdxs[u] != 255) return;

    sccIdxs[u] = idx;
    uint64_t allIn = inAdj[u];
    while (allIn)
    {
        uint64_t in = std::countr_zero(allIn);
        allIn &= allIn - 1;
        Assign(in, idx, inAdj, sccIdxs);
    }
}

bool RefineDomains(std::vector<uint64_t>& domains, uint8_t n)
{
    // Find a maximum matching, or return false if none exists
    std::vector<uint8_t> matchedSrc(n, 255);
    for (uint8_t src = 0; src < n; src++)
    {
        uint64_t visited = 0;
        if (!TryAugment(src, domains, matchedSrc, visited))
            return false;
    }

    // Orient the original bipartite graph so that matched egdes point dst -> src
    std::vector<uint64_t> outAdj(n * 2), inAdj(n * 2);
    for (uint8_t src = 0; src < n; src++)
    {
        for (uint8_t dst = 0; dst < n; dst++)
        {
            if ((~domains[src] >> dst) & 1ULL) continue;

            auto* adj1 = &outAdj;
            auto* adj2 = &inAdj;
            if (matchedSrc[dst] != src) std::swap(adj1, adj2);

            (*adj1)[dst + n]    |= 1ULL << src;
            (*adj2)[src]        |= 1ULL << (dst + n);
        }
    }

    // Extract SCCs
    uint64_t visited = 0;
    std::vector<uint8_t> L;
    L.reserve(n * 2);
    for (uint8_t u = 0; u < n * 2; u++)
        Visit(u, outAdj, visited, L);

    std::vector<uint8_t> sccIdxs(n * 2, 255);
    uint8_t idx = 0;
    for (uint8_t u : L | std::views::reverse)
    {
        if (sccIdxs[u] != 255) continue;
        Assign(u, idx, inAdj, sccIdxs);
        idx++;
    }

    // Remove edges if they are unmatched and lie in different SCCs
    for (uint8_t src = 0; src < n; src++)
    {
        uint64_t domainBits = domains[src];
        while (domainBits)
        {
            uint64_t dst = std::countr_zero(domainBits);
            domainBits &= domainBits - 1;

            if (matchedSrc[dst] == src) continue;
            if (sccIdxs[src] == sccIdxs[dst + n]) continue;

            // Remove edge
            domains[src] &= ~(1ULL << dst);
        }
    }

    return true;
}