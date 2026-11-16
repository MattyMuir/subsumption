#include "BruteSolver.h"

#include <numeric>
#include <algorithm>

BruteSolver::BruteSolver( uint8_t n_, bool symmetric_)
    : n(n_), symmetric(symmetric_) {}

SubsumptionResult BruteSolver::Solve(const std::vector<uint64_t>& a_, const std::vector<uint64_t>& b_)
{
	a = a_;
	b = std::unordered_set<uint64_t>{ b_.begin(), b_.end() };
    return symmetric ? SolveSym() : SolveUnsym();
}

bool BruteSolver::IsValidPerm(const Permutation& perm)
{
	return std::ranges::all_of(a, [&](uint64_t ax) { return b.contains(perm(ax)); });
}

SubsumptionResult BruteSolver::SolveUnsym()
{
    Permutation perm(n);
    std::iota(perm.begin(), perm.end(), 0);
    do
    {
		if (IsValidPerm(perm)) return DoesSubsume;
    } while (std::next_permutation(perm.begin(), perm.end()));

    return DoesntSubsume;
}

static inline Permutation SymmetricExpand(const Permutation& halfPerm)
{
	uint8_t n = halfPerm.size() * 2;
	Permutation perm{ halfPerm };
	perm.resize(n);
	for (uint8_t dst = n / 2; dst < n; dst++)
		perm[dst] = n - 1 - halfPerm[n - 1 - dst];
	return perm;
}

SubsumptionResult BruteSolver::SolveSym()
{
    uint8_t n2 = n / 2;
	Permutation sigma(n2);
    std::iota(sigma.begin(), sigma.end(), 0);
	do
	{
		for (uint32_t orientMask = 0; orientMask < (1u << n2); orientMask++)
		{
			Permutation halfPerm(n2);
			for (uint8_t k = 0; k < n2; k++)
			{
				bool flip = (orientMask >> k) & 1;
				uint8_t lo = sigma[k];
				uint8_t hi = n - 1 - sigma[k];
				halfPerm[k] = flip ? hi : lo;
			}

			Permutation perm = SymmetricExpand(halfPerm);
			if (IsValidPerm(perm)) return DoesSubsume;
		}
	} while (std::next_permutation(sigma.begin(), sigma.end()));

	return DoesntSubsume;
}