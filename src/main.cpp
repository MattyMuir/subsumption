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
		OutputSet aMirrorstrip = GetOutputs(aNet, n, false, true);
		OutputSet b = GetOutputs(bNet, n);

		NaiveSolver solver1{ a, b, n, symmetric };
		SubsumptionResult result1 = solver1.Solve();

		SubsumptionSolver solver2{ n, symmetric };
		SubsumptionResult result2 = solver2.Solve(aMirrorstrip.ToVector(), b.ToVector());

		std::println("{} {}", result1 == DoesSubsume, result2 == DoesSubsume);
		if (result1 != result2)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
			break;
		}
	}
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
	static auto allPrefixes = LoadPrefixFile("C:\\Users\\matty\\source\\repos\\SortNetSAT\\prefixes\\18_2_sym.txt");
	static auto allLayers = GetAllLayers(18, true);

	return PickRandom(allPrefixes) + PickRandom(allLayers);
}

void SpeedTest()
{
	uint8_t n = 18;
	bool symmetric = true;
	size_t depth = 3;

	for (;;)
	{
		//Network aNet = RandomNetworkLayered(n, depth, symmetric);
		//Network bNet = RandomNetworkLayered(n, depth, symmetric);
		Network aNet = Random18_3Sym();
		Network bNet = Random18_3Sym();

		auto a = GetOutputs(aNet, n).ToVector();
		auto b = GetOutputs(bNet, n).ToVector();

		SubsumptionSolver solver{ n, symmetric };
		Timer t;
		solver.Solve(a, b);
		t.Stop(true);

		if (t.GetSeconds() > 0.010)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
			break;
		}
	}
}

void Profile()
{
	uint8_t n = 18;
	bool symmetric = true;

	Network aNet = ParseNetwork("[(0,13),(4,17),(1,2),(15,16),(3,14),(5,6),(11,12),(7,10),(8,9),(0,8),(9,17),(1,15),(2,16),(3,7),(10,14),(4,13),(5,11),(6,12),(0,11),(6,17),(1,14),(3,16),(2,5),(12,15)]");
	Network bNet = ParseNetwork("[(0,13),(4,17),(1,2),(15,16),(3,14),(5,6),(11,12),(7,10),(8,9),(0,17),(1,16),(2,15),(3,6),(11,14),(4,10),(7,13),(5,12),(0,17),(1,4),(13,16),(2,15),(3,6),(11,14),(7,10)]");

	auto a = GetOutputs(aNet, n).ToVector();
	auto b = GetOutputs(bNet, n).ToVector();

	SubsumptionSolver solver{ n, symmetric };

	TIMER(t);
	for (size_t i = 0; i < 200; i++)
		solver.Solve(a, b);
	STOP_LOG(t);
}

int main()
{
	CorrectnessTest();
}