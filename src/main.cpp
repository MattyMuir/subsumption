#include <print>
#include <random>

#include <sortnetutils.h>

#include "Timer.h"
#include "TableSolver.h"
#include "NaiveSolver.h"

Network RandomNetwork(uint8_t n, size_t size)
{
	std::vector<CE> alphabet;
	for (uint8_t i = 0; i + 1 < n; i++)
		for (uint8_t j = i + 1; j < n; j++)
			alphabet.push_back({ i, j });

	static std::mt19937_64 gen{ 1 };
	std::uniform_int_distribution<size_t> dist{ 0, alphabet.size() - 1 };

	Network network;
	for (size_t i = 0; i < size; i++)
		network.push_back(alphabet[dist(gen)]);

	return network;
}

void CorrectnessTest()
{
	uint8_t n = 8;
	size_t size = 10;

	for (;;)
	{
		Network aNet = RandomNetwork(n, size + 5);
		Network bNet = RandomNetwork(n, size);

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);

		NaiveSolver naiveSolver{ a, b, n };
		SubsumptionResult naiveResult = naiveSolver.Solve();

		TableSolver TableSolver{ a, b, n };
		SubsumptionResult tableResult = TableSolver.Solve();

		std::println("{} {}", naiveResult == DoesSubsume, tableResult == DoesSubsume);
		if (naiveResult != tableResult)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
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
		Network aNet = RandomNetwork(n, size + 3);
		Network bNet = RandomNetwork(n, size);

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);

		Timer t;
		TableSolver solver{ a, b, n };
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
	TableSolver solver{ a, b, n };
	solver.Solve();
	STOP_LOG(t);
}

void SuccessRateTest()
{
	uint8_t n = 14;
	size_t size = 14;
	size_t maxSearches = 0;

	size_t total = 0, successful = 0;
	for (;;)
	{
		Network aNet = RandomNetwork(n, size + 8);
		Network bNet = RandomNetwork(n, size);

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);
		if (a.Size() > b.Size()) continue;

		TableSolver solver{ a, b, n };
		SubsumptionResult result = solver.Solve(maxSearches);

		total++;
		if (result != Unknown)
			successful++;

		std::println("Success Rate: {}%", (double)successful / total * 100.0);
	}
}

int main()
{
	CorrectnessTest();
	Profile();
}