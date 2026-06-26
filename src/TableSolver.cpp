#include "TableSolver.h"

#include <algorithm>
#include <bit>

#include <immintrin.h>

TableSolver::TableSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_)
	: a(a_), b(b_), n(n_), domains(n), perm(n, Unassigned), bPatterns(n + 1)
{
	// Compute column sums
	std::vector<uint32_t> aColumnSum(n), bColumnSum(n);
	for (uint64_t ax : a)
		for (uint8_t bi = 0; bi < n; bi++)
			aColumnSum[bi] += (ax >> bi) & 1;
	for (uint64_t bx : b)
		for (uint8_t bi = 0; bi < n; bi++)
			bColumnSum[bi] += (bx >> bi) & 1;

	// Compute domains using the column sums
	for (uint8_t src = 0; src < n; src++)
		for (uint8_t dst = 0; dst < n; dst++)
			if (aColumnSum[src] <= bColumnSum[dst])
				domains[src].push_back(dst);

	// Initialize pattern LUTs
	for (std::vector<uint32_t>& patternLut : bPatterns)
		patternLut.resize(1ULL << n);
}

SubsumptionResult TableSolver::Solve(size_t maxSearches_)
{
	if (EarlyReject()) return DoesntSubsume;

	maxSearches = maxSearches_ ? maxSearches_ : std::numeric_limits<size_t>::max();
	try
	{
		bool result = Search();
		return result ? DoesSubsume : DoesntSubsume;
	}
	catch (const SearchLimitReached&)
	{
		return Unknown;
	}
}

bool TableSolver::EarlyReject()
{
	if (a.Size() > b.Size())
		return true;
	
	for (const auto& domain : domains)
		if (domain.empty())
			return true;

	return false;
}

uint8_t TableSolver::PickBranchPosition()
{
	// Pick the source location with the fewest remaining destinations in its domain
	uint8_t bestSrc = 0;
	size_t fewestDest = n + 1;
	for (uint8_t src = 0; src < n; src++)
	{
		if (SourceUsed(src)) continue;

		// Count unused destinations for this src
		size_t numDest = 0;
		for (uint8_t dst : domains[src])
			if (!DestUsed(dst))
				numDest++;

		// Update best
		if (numDest < fewestDest)
		{
			bestSrc = src;
			fewestDest = numDest;
		}
	}

	return bestSrc;
}

bool TableSolver::SourceUsed(uint8_t src)
{
	return std::ranges::contains(perm, src);
}

bool TableSolver::DestUsed(uint8_t dst)
{
	return perm[dst] != Unassigned;
}

void TableSolver::Assign(uint8_t src, uint8_t dst)
{
	perm[dst] = src;
	numAssigned++;
}

void TableSolver::Unassign(uint8_t dst)
{
	perm[dst] = Unassigned;
	numAssigned--;
}

bool TableSolver::IsValidPermutation()
{
	// Get a mask of all destination bits assigned so far
	uint64_t dstMask = 0;
	for (uint8_t i = 0; i < n; i++)
		if (DestUsed(i))
			dstMask |= 1ULL << i;

	// Insert elements of b into the LUTs
	for (uint64_t bx : b)
	{
		uint64_t bitCount = std::popcount(bx);
		bPatterns[bitCount][_pext_u64(bx, dstMask)]++;
	}

	// Check if every element of 'a' has a matching pattern
	bool isValid = true;
	for (uint64_t ax : a)
	{
		uint64_t bitCount = std::popcount(ax);
		uint64_t permuted = Permute(ax, perm);
		if (!bPatterns[bitCount][_pext_u64(permuted, dstMask)])
		{
			isValid = false;
			break;
		}
	}

	// Reset the LUTs
	for (uint64_t bx : b)
	{
		uint64_t bitCount = std::popcount(bx);
		bPatterns[bitCount][_pext_u64(bx, dstMask)] = 0;
	}

	return isValid;
}

bool TableSolver::Search()
{
	// Base case: all positions assigned
	if (numAssigned == n) return true;

	// Check if search limit has been reached
	if (++numSearches >= maxSearches)
		throw SearchLimitReached{};

	uint8_t src = PickBranchPosition();

	for (uint8_t dst : domains[src])
	{
		if (DestUsed(dst)) continue;

		// Make the assignment
		Assign(src, dst);

		// Check if the assignment is valid
		bool isValid = IsValidPermutation();
		if (!isValid) { Unassign(dst); continue; }

		// Recurse
		if (Search())
			return true;

		// This assignment failed, undo it
		Unassign(dst);
	}

	return false;
}