#include <vector>

// domains[src] stores a mask of destination bits that 'src' can be mapped to under permutation
// returns 'true' if the domains permit a perfect matching
// Requires n <= 32
bool RefineDomains(std::vector<uint64_t>& domains, uint8_t n);