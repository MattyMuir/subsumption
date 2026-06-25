#pragma once
#include <chrono>

#include <sortnetutils.h>

#include "SubsumptionResult.h"

class ClaudeSolver
{
public:
    ClaudeSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_);

    SubsumptionResult Solve(std::chrono::milliseconds timeout = std::chrono::milliseconds(5000));
    const std::vector<int>& GetPerm() const;

private:
    OutputSet a, b;
    uint8_t n;
    std::vector<int> perm;
    std::vector<bool> used;
    std::vector<std::vector<int>> domains;
    std::chrono::steady_clock::time_point deadline;
    bool timedOut = false;

    int PickNextVar();
    bool Backtrack(int assignedCount, std::vector<std::vector<int>>& cand);
};