#include <print>

#include <subsumption.h>

int main()
{
	uint8_t n = 8;
	size_t depth = 2;
	bool symmetric = false;

	SubsumptionSolver solver{ n, symmetric };
	for (;;)
	{
		Network aNet = RandomNetworkLayered(n, depth, symmetric);
		Network bNet = RandomNetworkLayered(n, depth, symmetric);

		std::vector<uint64_t> a = FactoredOutputSet{ aNet, n }.ToVector();
		std::vector<uint64_t> b = FactoredOutputSet{ bNet, n }.ToVector();

		SubsumptionResult subsumes = solver.Solve(a, b);
		if (subsumes == DoesSubsume)
		{
			std::println("{}\n\n{}", aNet, bNet);
			return 0;
		}
	}
}