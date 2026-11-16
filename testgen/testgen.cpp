#include <print>
#include <limits>
#include <unordered_set>
#include <algorithm>
#include <string>
#include <fstream>
#include <filesystem>

#include <subsumption.h>

Network FindGoodNetwork(uint8_t n, size_t depth, bool symmetric, size_t iter)
{
	Network bestNetwork = {};
	size_t fewestOutputs = std::numeric_limits<size_t>::max();

	for (size_t i = 0; i < iter; i++)
	{
		Network network = RandomNetworkLayered(n, depth, symmetric);
		size_t numOutputs = FactoredOutputSet{ network, n }.Size();

		if (numOutputs < fewestOutputs)
		{
			fewestOutputs = numOutputs;
			bestNetwork = network;
		}
	}

	return bestNetwork;
}

bool IsValidPerm(const std::vector<uint64_t>& a, const std::vector<uint64_t>& b, const Permutation& perm)
{
	std::unordered_set<uint64_t> bSet{ b.begin(), b.end() };
	return std::ranges::all_of(a, [&](uint64_t ax) { return bSet.contains(perm(ax)); });
}

Network FindSubsumed(uint8_t n, size_t depth, bool symmetric, const Network& aNet)
{
	std::vector<uint64_t> a = FactoredOutputSet{ aNet, n }.ToVector();

	SubsumptionSolver solver{ n, symmetric };
	for (;;)
	{
		Network bNet = RandomNetworkLayered(n, depth, symmetric);
		std::vector<uint64_t> b = FactoredOutputSet{ bNet, n }.ToVector();

		SubsumptionResult subsumes = solver.Solve(a, b);
		if (subsumes == DoesSubsume)
		{
			// Verify the permutation
			Permutation perm = solver.GetPerm();
			if (IsValidPerm(a, b, perm)) return bNet;
			std::println("Bug! {}\n\n{}", aNet, bNet);
		}
	}
}

std::vector<std::pair<Network, Network>> FindSubsumedPairs(uint8_t n, size_t depth, bool symmetric, size_t num)
{
	std::vector<std::pair<Network, Network>> pairs;
	for (size_t i = 0; i < num; i++)
	{
		Network aNet = FindGoodNetwork(n, depth, symmetric, 50);
		Network bNet = FindSubsumed(n, depth, symmetric, aNet);
		pairs.emplace_back(aNet, bNet);
		std::print("Found {} pairs\r", pairs.size());
	}
	return pairs;
}

void SavePairs(const std::filesystem::path& dir, const std::vector<std::pair<Network, Network>>& pairs)
{
	if (!std::filesystem::exists(dir))
		std::filesystem::create_directory(dir);

	std::ofstream aFile{ dir / "a.txt" };
	std::ofstream bFile{ dir / "b.txt" };

	for (const auto& [a, b] : pairs)
	{
		aFile << std::format("{}\n", a);
		bFile << std::format("{}\n", b);
	}
}

int main()
{
	auto pairs = FindSubsumedPairs(18, 3, true, 1000);
	SavePairs("C:\\Users\\matty\\source\\repos\\Subsumption\\testdata\\yes_n18d3sym", pairs);
}