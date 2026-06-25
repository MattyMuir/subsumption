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

	static std::mt19937_64 gen{ std::random_device{}() };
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
		SubsumptionResult hashResult = TableSolver.Solve();

		std::println("{} {}", naiveResult == DoesSubsume, hashResult == DoesSubsume);
		if (naiveResult != hashResult)
		{
			std::println("{}", aNet);
			std::println("{}", bNet);
			break;
		}
	}
}

void SpeedTest()
{
	uint8_t n = 9;
	size_t size = 9;

	for (;;)
	{
		Network aNet = RandomNetwork(n, size + 3);
		Network bNet = RandomNetwork(n, size);

		OutputSet a = GetOutputs(aNet, n);
		OutputSet b = GetOutputs(bNet, n);

		Timer t;
		NaiveSolver solver{ a, b, n };
		solver.Solve();
		t.Stop(true);
	}
}

void Profile()
{
	uint8_t n = 14;
	Network aNet = ParseNetwork("[(5,12),(7,10),(12,13),(2,8),(0,12),(7,13),(10,13),(9,10),(5,8),(5,11),(1,8),(2,13),(3,7),(6,7),(0,7),(4,11),(0,13),(9,12),(1,11)]");
	Network bNet = ParseNetwork("[(4,12),(3,8),(6,12),(8,9),(4,9),(0,6),(4,12),(2,11),(0,12),(0,6),(2,4),(8,9),(0,12),(6,7)]");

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
	SuccessRateTest();
}