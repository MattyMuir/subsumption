#include "ClaudeSolver.h"

#include <numeric>

ClaudeSolver::ClaudeSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_)
	: a(a_), b(b_), n(n_) {}

SubsumptionResult ClaudeSolver::Solve(std::chrono::milliseconds timeout)
{
    deadline = std::chrono::steady_clock::now() + timeout;
    timedOut = false;
    perm.assign(n, -1);

    if (a.Size() > b.Size()) return DoesntSubsume;
    if (a.Size() == 0)
    {
        std::iota(perm.begin(), perm.end(), 0);
        return DoesSubsume;
    }

    std::vector<int> pcA(n, 0), pcB(n, 0);
    for (uint64_t x : a)
        for (int j = 0; j < n; j++)
            pcA[j] += (x >> j) & 1;

    for (uint64_t y : b)
        for (int k = 0; k < n; k++)
            pcB[k] += (y >> k) & 1;

    domains.assign(n, {});
    for (int j = 0; j < n; j++)
        for (int k = 0; k < n; k++)
            if (pcB[k] >= pcA[j]) domains[j].push_back(k);

    used.assign(n, false);

    std::vector<std::vector<int>> initCand(a.Size());
    for (size_t i = 0; i < a.Size(); i++)
    {
        initCand[i].resize(b.Size());
        for (size_t t = 0; t < b.Size(); t++)
            initCand[i][t] = (int)t;
    }

    bool found = Backtrack(0, initCand);
    if (timedOut) return Unknown;
    return found ? DoesSubsume : DoesntSubsume;
}

const std::vector<int>& ClaudeSolver::GetPerm() const
{
    return perm;
}

int ClaudeSolver::PickNextVar()
{
    int best = -1, bestSize = std::numeric_limits<int>::max();
    for (int j = 0; j < n; j++)
    {
        if (perm[j] != -1) continue;
        int sz = 0;
        for (int k : domains[j]) if (!used[k]) sz++;
        if (sz < bestSize) { bestSize = sz; best = j; }
    }
    return best;
}

bool ClaudeSolver::Backtrack(int assignedCount, std::vector<std::vector<int>>& cand)
{
    // Check the clock only every 256 calls to keep the overhead of
    // std::chrono::steady_clock::now() from dominating the search.
    if (
        std::chrono::steady_clock::now() >= deadline)
    {
        timedOut = true;
    }
    if (timedOut) return false;

    if (assignedCount == n) return true;

    int j = PickNextVar();

    for (int k : domains[j])
    {
        if (used[k]) continue;

        std::vector<std::vector<int>> newCand = cand;
        bool ok = true;
        for (size_t i = 0; i < a.Size() && ok; i++)
        {
            int bitJ = (a[i] >> j) & 1;
            std::vector<int> filtered;
            filtered.reserve(newCand[i].size());
            for (int idx : newCand[i])
                if (((b[idx] >> k) & 1) == bitJ) filtered.push_back(idx);
            if (filtered.empty()) { ok = false; break; }
            newCand[i] = std::move(filtered);
        }
        if (!ok) continue;

        perm[j] = k; used[k] = true;
        if (Backtrack(assignedCount + 1, newCand)) return true;
        perm[j] = -1; used[k] = false;

        if (timedOut) return false;
    }
    return false;
}