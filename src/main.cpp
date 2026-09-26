#include <print>
#include <random>
#include <fstream>

#include <sortnetutils.h>

#include "Timer.h"
#include "SubsumptionSolver.h"
#include "NaiveSolver.h"
#include "random.h"
#include "tests.h"
#include "NetworkSignature.h"
#include "DomainRefiner.h"

std::vector<uint64_t> LoadFile(const std::string& filepath)
{
	std::ifstream file{ filepath };

	std::vector<uint64_t> vals;
	std::string line;
	while (std::getline(file, line))
		vals.push_back(std::stoull(line));
	return vals;
}

void SpeedTest()
{
	// Construct solver
	uint8_t n = 18;
	bool symmetric = true;
	SubsumptionSolver solver{ n, symmetric };
	
	std::vector<uint64_t> a = LoadFile("C:\\Users\\matty\\source\\repos\\SortNetSAT\\out\\build\\x64-release\\src\\unextendable3.txt");

	size_t numCompleted = 0;
	double totalTime = 0;
	size_t totalSearches = 0, maxSearches = 0;
	for (;;)
	{
		// Pick random networks and outputs
		//Network aNet = Random18_3Sym();
		Network bNet = Random18_3Sym();
		//auto a = FactoredOutputSet{ aNet, n }.ToVector();
		auto b = FactoredOutputSet{ bNet, n }.ToVector();

#if 0
		// Skip trivial cases
		NetworkSignature aSig{ n };
		aSig.Construct(a, true);
		NetworkSignature bSig{ n };
		bSig.Construct(b, true);
		if (aSig > bSig) continue;
#else
		// Skip trivial cases
		if (a.size() > b.size()) continue;
#endif

		// Run solver
		Timer t;
		solver.Solve(a, b);
		t.Stop();

		size_t numSearches = solver.GetNumSearches();

		// Update stats
		numCompleted++;
		totalTime += t.GetSeconds();
		totalSearches += numSearches;
		maxSearches = std::max(maxSearches, numSearches);

		// Log stats
		if (numCompleted % 100 == 0)
		{
			std::print("Avg. time {:.5f}ms    Avg. searches {:.3f}    Max searches {}    \r",
				totalTime / numCompleted * 1000.0,
				(double)totalSearches / numCompleted,
				maxSearches);
		}
	}
}

void Profile()
{
	uint8_t n = 18;
	bool symmetric = true;

	Network aNet = ParseNetwork("[(0,13),(4,17),(1,2),(15,16),(3,14),(5,6),(11,12),(7,10),(8,9),(0,17),(1,16),(2,15),(3,6),(11,14),(4,8),(9,13),(5,10),(7,12),(0,5),(12,17),(1,14),(3,16),(2,10),(7,15),(4,9),(8,13),(6,11)]");
	Network bNet = ParseNetwork("[(0,17),(1,16),(2,15),(3,14),(4,13),(5,12),(6,11),(7,10),(8,9),(1,13),(4,16),(2,14),(3,15),(5,11),(6,12),(7,9),(8,10),(0,16),(1,17),(5,12),(6,11),(7,10),(8,9)]");
	auto a = FactoredOutputSet{ aNet, n }.ToVector();
	auto b = FactoredOutputSet{ bNet, n }.ToVector();

	SubsumptionSolver solver{ n, symmetric };

	TIMER(t);
	for (size_t i = 0; i < 30; i++)
		solver.Solve(a, b);
	STOP_LOG(t);
}

int main()
{
	uint8_t n = 12;
	size_t depth = 3;
	bool symmetric = true;

	SubsumptionSolver solver{ n, symmetric };
	for (size_t i = 0; i < 1000; i++)
	{
		Network aNet = RandomNetworkLayered(n, depth, symmetric);
		Network bNet = RandomNetworkLayered(n, depth, symmetric);

		std::vector<uint64_t> a = FactoredOutputSet{ aNet, n }.ToVector();
		std::vector<uint64_t> b = FactoredOutputSet{ bNet, n }.ToVector();

		auto result = solver.Solve(a, b);
		if (result == DoesSubsume)
			std::println("Num perms: {}", solver.GetAllPerms().size());
	}
}