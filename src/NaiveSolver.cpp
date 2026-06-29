#include "NaiveSolver.h"

#include <numeric>
#include <algorithm>

NaiveSolver::NaiveSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_, bool symmetric_)
    : a(a_), b(b_), n(n_), symmetric(symmetric_) {}

SubsumptionResult NaiveSolver::Solve()
{
    return symmetric ? SolveSym() : SolveUnsym();
}

SubsumptionResult NaiveSolver::SolveUnsym()
{
    std::vector<uint8_t> perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    do
    {
        for (uint64_t ax : a)
            if (!b.Contains(Permute(ax, perm)))
                goto next_perm;

        return DoesSubsume;
next_perm:
    } while (std::next_permutation(perm.begin(), perm.end()));

    return DoesntSubsume;
}

static inline std::vector<uint8_t> SymmetricExpand(const std::vector<uint8_t>& halfPerm)
{
	uint8_t n = halfPerm.size() * 2;
	std::vector<uint8_t> perm(halfPerm.size() * 2);
	for (uint8_t dst = 0; dst < halfPerm.size(); dst++)
	{
		uint8_t src = halfPerm[dst];
		perm[dst] = src;
		perm[n - 1 - dst] = n - 1 - src;
	}
	return perm;
}

SubsumptionResult NaiveSolver::SolveSym()
{
    uint8_t n2 = n / 2;
    std::vector<uint8_t> sigma(n2);
    std::iota(sigma.begin(), sigma.end(), 0);
	do
	{
		for (uint32_t orientMask = 0; orientMask < (1u << n2); orientMask++)
		{
			std::vector<uint8_t> halfPerm(n2);
			for (uint8_t k = 0; k < n2; k++)
			{
				bool flip = (orientMask >> k) & 1;
				uint8_t lo = sigma[k];
				uint8_t hi = n - 1 - sigma[k];
				halfPerm[k] = flip ? hi : lo;
			}

			std::vector<uint8_t> perm = SymmetricExpand(halfPerm);
			for (uint64_t ax : a)
				if (!b.Contains(Permute(ax, perm)))
					goto next_perm;

			return DoesSubsume;
next_perm:
		}
	} while (std::next_permutation(sigma.begin(), sigma.end()));

	return DoesntSubsume;
}