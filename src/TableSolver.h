#pragma once
#include <sortnetutils.h>

#include "SubsumptionResult.h"

class TableSolver
{
protected:
	// Use '63' as the placeholder so that shifting by this value is not UB
	static constexpr uint8_t Unassigned = 63;

	class SearchLimitReached {};

public:
	TableSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_);

	SubsumptionResult Solve(size_t maxSearches_ = 0);

protected:
	// === Parameters ===
	OutputSet a, b;
	uint8_t n;
	size_t maxSearches;

	// === Constant State ===
	// domains[src] stores a list of valid destinations that 'src' can be mapped to under permutation
	std::vector<std::vector<uint8_t>> domains;

	// === Backtrack State ===
	// Working permutation using the 'gather' convention
	std::vector<uint8_t> perm;
	uint8_t numAssigned = 0;
	std::vector<std::vector<uint32_t>> bPatterns;
	size_t numSearches = 0;

	bool EarlyReject();
	uint8_t PickBranchPosition();
	bool SourceUsed(uint8_t src);
	bool DestUsed(uint8_t dst);
	void Assign(uint8_t src, uint8_t dst);
	void Unassign(uint8_t dst);
	bool IsValidPermutation();
	bool Search();
};