#include <print>
#include <random>
#include <fstream>

#include <sortnetutils.h>

#include "Timer.h"
#include "TableSolver.h"
#include "NaiveSolver.h"

void CorrectnessTest()
{
	uint8_t n = 8;
	bool symmetric = true;
	size_t depth = 2;

	for (;;)
	{
		Network aNet = RandomNetworkLayered(n, depth, symmetric);
		Network bNet = RandomNetworkLayered(n, depth, symmetric);

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);

		NaiveSolver solver1{ a, b, n, symmetric };
		SubsumptionResult result1 = solver1.Solve();

		TableSolver solver2{ a, b, n, symmetric };
		SubsumptionResult result2 = solver2.Solve();

		std::println("{} {}", result1 == DoesSubsume, result2 == DoesSubsume);
		if (result1 != result2)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
			std::println("Symmetric: {} {}", IsSymmetric(aNet, n), IsSymmetric(bNet, n));
			break;
		}
	}
}

void SpeedTest()
{
	uint8_t n = 16;
	size_t size = 16;

	for (;;)
	{
		Network aNet = RandomNetworkSized(n, size + 3, false);
		Network bNet = RandomNetworkSized(n, size, false);

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);

		Timer t;
		TableSolver solver{ a, b, n, false };
		solver.Solve();
		t.Stop(true);

		if (t.GetSeconds() > 3.0)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
			break;
		}
	}
}

void Profile()
{
	uint8_t n = 16;
	Network aNet = ParseNetwork("[(5,12),(10,12),(3,6),(0,5),(2,7),(10,12),(2,5),(4,13),(0,3),(4,11),(14,15),(5,14),(11,13),(9,15),(1,6),(8,12),(4,10),(5,7),(7,11)]");
	Network bNet = ParseNetwork("[(0,2),(3,15),(1,8),(0,7),(1,10),(0,2),(0,11),(0,1),(1,3),(1,14),(10,15),(5,10),(11,12),(0,3),(7,15),(7,13)]");

	OutputSet a = GetOutputs(aNet, n);
	OutputSet b = GetOutputs(bNet, n);

	TIMER(t);
	TableSolver solver{ a, b, n, false };
	solver.Solve();
	STOP_LOG(t);
}

std::vector<Network> LoadPrefixFile(const std::string& filepath)
{
	std::vector<Network> prefixes;

	std::ifstream file{ filepath };
	std::string line;
	while (std::getline(file, line))
		prefixes.push_back(ParseNetwork(line));

	return prefixes;
}

template <typename Ty>
const Ty& PickRandom(const std::vector<Ty>& vec)
{
	static std::mt19937_64 gen{ std::random_device{}() };
	std::uniform_int_distribution<size_t> dist{ 0, vec.size() - 1 };
	return vec[dist(gen)];
}

void SuccessRateTest()
{
	uint8_t n = 18;
	size_t maxSearches = 2000;

	auto allPrefixes = LoadPrefixFile("C:\\Users\\matty\\source\\repos\\SortNetSAT\\prefixes\\sym_18_2.txt");
	auto allLayers = GetAllLayers(n, true);

	size_t total = 0, successful = 0;
	for (;;)
	{
		Network aNet = Concatenate(PickRandom(allPrefixes), PickRandom(allLayers));
		Network bNet = Concatenate(PickRandom(allPrefixes), PickRandom(allLayers));

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);
		if (a.Size() > b.Size()) continue;

		TableSolver solver{ a, b, n, false };
		SubsumptionResult result = solver.Solve(maxSearches);

		total++;
		if (result != Unknown)
			successful++;

		std::println("Success Rate: {:.3f}%", (double)successful / total * 100.0);
		//std::println("Subsumes: {}", result == DoesSubsume);
		//std::println("{} {}", a.Size(), b.Size());
	}
}

int main()
{
	CorrectnessTest();
}