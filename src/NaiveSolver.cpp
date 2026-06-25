#include "NaiveSolver.h"

#include <numeric>
#include <algorithm>

NaiveSolver::NaiveSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_)
    : a(a_), b(b_), n(n_) {}

SubsumptionResult NaiveSolver::Solve()
{
    std::vector<uint8_t> perm(n);
    std::iota(perm.begin(), perm.end(), 0);

    do
    {
        bool isSubset = true;
        for (uint64_t ax : a)
            if (!b.Contains(Permute(ax, perm)))
                { isSubset = false; break; }

        if (isSubset)
            return DoesSubsume;
    } while (std::next_permutation(perm.begin(), perm.end()));

    return DoesntSubsume;
}