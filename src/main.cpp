#include <print>
#include <random>
#include <fstream>

#include <sortnetutils.h>

#include "Timer.h"
#include "SubsumptionSolver.h"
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

		SubsumptionSolver solver2{ n, symmetric };
		SubsumptionResult result2 = solver2.Solve(a.ToVector(), b.ToVector());

		std::println("{} {}", result1 == DoesSubsume, result2 == DoesSubsume);
		if (result1 != result2)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
			break;
		}
	}
}

void SpeedTest()
{
	uint8_t n = 8;
	bool symmetric = true;
	size_t depth = 2;

	for (;;)
	{
		Network aNet = RandomNetworkLayered(n, depth, symmetric);
		Network bNet = RandomNetworkLayered(n, depth, symmetric);

		auto a = GetOutputs(aNet, n).ToVector();
		auto b = GetOutputs(bNet, n).ToVector();

		SubsumptionSolver solver{ n, symmetric };
		Timer t;
		solver.Solve(a, b);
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
	bool symmetric = false;
	Network aNet = ParseNetwork("[(5,12),(10,12),(3,6),(0,5),(2,7),(10,12),(2,5),(4,13),(0,3),(4,11),(14,15),(5,14),(11,13),(9,15),(1,6),(8,12),(4,10),(5,7),(7,11)]");
	Network bNet = ParseNetwork("[(0,2),(3,15),(1,8),(0,7),(1,10),(0,2),(0,11),(0,1),(1,3),(1,14),(10,15),(5,10),(11,12),(0,3),(7,15),(7,13)]");

	auto a = GetOutputs(aNet, n).ToVector();
	auto b = GetOutputs(bNet, n).ToVector();

	SubsumptionSolver solver{ n, symmetric };

	TIMER(t);
	solver.Solve(a, b);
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

Network Random18_3Sym()
{
	static auto allPrefixes = LoadPrefixFile("C:\\Users\\matty\\source\\repos\\SortNetSAT\\prefixes\\sym_18_2.txt");
	static auto allLayers = GetAllLayers(18, true);

	return PickRandom(allPrefixes) + PickRandom(allLayers);
}

int main()
{
	CorrectnessTest();
}