#include <print>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <random>
#include <unordered_set>

#include <subsumption.h>

#include "BruteSolver.h"

#define ERROR(fmt, ...) { std::println(stderr, fmt, __VA_ARGS__); return 1; }

int RandomNetworksTest(uint8_t n, size_t depth, bool symmetric, size_t numIter)
{
	BruteSolver bruteSolver{ n, symmetric };
	SubsumptionSolver solver{ n, symmetric };
	for (size_t i = 0; i < numIter; i++)
	{
		Network aNet = RandomNetworkLayered(n, depth, symmetric);
		Network bNet = RandomNetworkLayered(n, depth, symmetric);

		std::vector<uint64_t> a = FactoredOutputSet{ aNet, n }.ToVector();
		std::vector<uint64_t> b = FactoredOutputSet{ bNet, n }.ToVector();

		if (a.size() > b.size())
		{
			std::swap(aNet, bNet);
			std::swap(a, b);
		}

		SubsumptionResult expected = bruteSolver.Solve(a, b);
		SubsumptionResult actual = solver.Solve(a, b);
		if (expected != actual)
			ERROR("a: {}\n\nb:{}", aNet, bNet);
	}

	return 0;
}

int UnitTest(uint8_t n, bool symmetric, const std::filesystem::path& dir, SubsumptionResult expected)
{
	std::ifstream aFile{ dir / "a.txt" };
	std::ifstream bFile{ dir / "b.txt" };

	if (!aFile || !bFile) ERROR("Couldn't open unit test file");

	SubsumptionSolver solver{ n, symmetric };
	for (;;)
	{
		std::string aNetStr, bNetStr;
		if (!std::getline(aFile, aNetStr)) break;
		if (!std::getline(bFile, bNetStr)) break;

		Network aNet = ParseNetwork(aNetStr);
		Network bNet = ParseNetwork(bNetStr);

		std::vector<uint64_t> a = FactoredOutputSet{ aNet, n }.ToVector();
		std::vector<uint64_t> b = FactoredOutputSet{ bNet, n }.ToVector();

		SubsumptionResult result = solver.Solve(a, b);
		if (result != expected)
			ERROR("a: {}\n\nb:{}", aNet, bNet);
	}

	return 0;
}

std::vector<uint64_t> RandomSet(uint8_t n, size_t size)
{
	static std::mt19937_64 gen{ std::random_device{}() };
	std::uniform_int_distribution<uint64_t> dist{ 0, (1ULL << n) - 1 };

	std::unordered_set<uint64_t> set;
	while (set.size() < size) set.insert(dist(gen));
	return { set.begin(), set.end() };
}

int RandomSetTest(uint8_t n, bool symmetric, size_t numIter)
{
	static std::mt19937_64 gen{ std::random_device{}() };
	std::uniform_int_distribution<size_t> sizeDist{ 1, (1ULL) << n };

	BruteSolver bruteSolver{ n, symmetric };
	SubsumptionSolver solver{ n, symmetric };
	for (size_t i = 0; i < numIter; i++)
	{
		size_t aSize = sizeDist(gen);
		size_t bSize = sizeDist(gen);
		if (aSize > bSize) std::swap(aSize, bSize);

		std::vector<uint64_t> a = RandomSet(n, aSize);
		std::vector<uint64_t> b = RandomSet(n, bSize);

		SubsumptionResult expected = bruteSolver.Solve(a, b);
		SubsumptionResult actual = solver.Solve(a, b);
		if (expected != actual)
			ERROR("a: {}\n\nb:{}", a, b);
	}

	return 0;
}

int main(int argc, char** argv)
{
#if 1
	// Check number of arguments is correct
	if (argc != 2)
		ERROR("Test must have exactly one extra argument");

	// Parse text index
	std::string arg{ argv[1] };
	size_t testIdx;
	auto convRes = std::from_chars(arg.data(), arg.data() + arg.size(), testIdx);
	if (convRes.ec != std::errc())
		ERROR("Test index could not be parsed");
#else
	size_t testIdx = 22;
#endif

	switch (testIdx)
	{
	case 0:		return RandomNetworksTest(3, 2, false, 1'000);
	case 1:		return RandomNetworksTest(3, 3, false, 1'000);
	case 2:		return RandomNetworksTest(4, 2, false, 1'000);
	case 3:		return RandomNetworksTest(4, 3, false, 1'000);
	case 4:		return RandomNetworksTest(5, 2, false, 1'000);
	case 5:		return RandomNetworksTest(5, 3, false, 1'000);
	case 6:		return RandomNetworksTest(6, 2, false, 1'000);
	case 7:		return RandomNetworksTest(6, 3, false, 1'000);
	case 8:		return RandomNetworksTest(7, 2, false, 1'000);
	case 9:		return RandomNetworksTest(7, 3, false, 1'000);
	case 10:	return RandomNetworksTest(8, 2, false, 1'000);
	case 11:	return RandomNetworksTest(8, 3, false, 1'000);
	case 12:	return RandomNetworksTest(4, 2, true, 1'000);
	case 13:	return RandomNetworksTest(4, 3, true, 1'000);
	case 14:	return RandomNetworksTest(6, 2, true, 1'000);
	case 15:	return RandomNetworksTest(6, 3, true, 1'000);
	case 16:	return RandomNetworksTest(8, 2, true, 1'000);
	case 17:	return RandomNetworksTest(8, 3, true, 1'000);
	case 18:	return RandomNetworksTest(10, 2, true, 1'000);
	case 19:	return RandomNetworksTest(10, 3, true, 1'000);
	case 20:	return UnitTest(17, false, PROJECT_DIR "/testdata/yes_n17d3unsym", DoesSubsume);
	case 21:	return UnitTest(18, false, PROJECT_DIR "/testdata/yes_n18d3unsym", DoesSubsume);
	case 22:	return UnitTest(18, true, PROJECT_DIR "/testdata/yes_n18d3sym", DoesSubsume);
	case 23:	return RandomSetTest(3, false, 1'000);
	case 24:	return RandomSetTest(4, false, 1'000);
	case 25:	return RandomSetTest(5, false, 1'000);
	case 26:	return RandomSetTest(6, false, 1'000);
	case 27:	return RandomSetTest(7, false, 1'000);
	case 28:	return RandomSetTest(8, false, 1'000);
	case 29:	return RandomSetTest(4, true, 1'000);
	case 30:	return RandomSetTest(6, true, 1'000);
	case 31:	return RandomSetTest(8, true, 1'000);
	case 32:	return RandomSetTest(10, true, 1'000);
	default: ERROR("Invalid test index");
	}
}