#include <print>
#include <charconv>
#include <filesystem>
#include <fstream>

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
	default: ERROR("Invalid test index");
	}
}