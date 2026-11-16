#pragma once
#include <unordered_set>

#include <sortnetutils.h>
#include <subsumption.h>

class BruteSolver
{
public:
	BruteSolver(uint8_t n_, bool symmetric_);

	SubsumptionResult Solve(const std::vector<uint64_t>& a_, const std::vector<uint64_t>& b_);

protected:
	uint8_t n;
	bool symmetric;

	std::vector<uint64_t> a;
	std::unordered_set<uint64_t> b;

	bool IsValidPerm(const Permutation& perm);
	SubsumptionResult SolveUnsym();
	SubsumptionResult SolveSym();
};