#include <print>
#include <random>
#include <unordered_set>
#include <fstream>

#include <subsumption.h>

#include "Timer.h"

void Profile()
{

}

std::vector<Network> ParsePrefixFile(const std::string& filepath)
{
	std::ifstream file{ filepath };
	if (!file)
		std::println(stderr, "Failed to open file!");

	std::vector<Network> prefixes;
	std::string prefixStr;
	while (std::getline(file, prefixStr))
		prefixes.emplace_back(ParseNetwork(prefixStr));

	return prefixes;
}

std::vector<uint64_t> LoadUnextendable(const std::string& filepath)
{
	std::ifstream file{ filepath };
	std::vector<uint64_t> set;
	std::string xStr;
	while (std::getline(file, xStr))
		set.push_back(std::stoull(xStr));
	return set;
}

void Profile(std::vector<Network>& allPrefixes)
{
	uint8_t n = 18;
	bool symmetric = true;
	std::vector<uint64_t> a = LoadUnextendable(PROJECT_DIR "/profiledata/unextendable.txt");
	
	static std::mt19937_64 gen{ 0 };
	std::ranges::shuffle(allPrefixes, gen);
	
	double totalTime = 0;
	SubsumptionSolver solver{ n, symmetric };
	for (size_t i = 0; i < 50'000; i++)
	{
		std::vector<uint64_t> b = FactoredOutputSet{ allPrefixes[i], n }.ToVector();

		Timer t;
		solver.Solve(a, b);
		t.Stop();
		totalTime += t.GetSeconds();
	}

	std::println("{:.5f}", totalTime);
	//std::println("Num LUTs: {}", solver.GetNumLUTs());
}

int main()
{
	auto allPrefixes = ParsePrefixFile(PROJECT_DIR "/profiledata/18_3_sym.txt");
	Profile(allPrefixes);
	Profile(allPrefixes);
	Profile(allPrefixes);
	Profile(allPrefixes);
	Profile(allPrefixes);
}