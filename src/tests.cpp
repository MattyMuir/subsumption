#include "tests.h"

#include <print>

#include <sortnetutils.h>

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