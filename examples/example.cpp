#include <print>

#include <subsumption.h>

int main()
{
	std::vector<uint64_t> a{ 1, 2, 3, 4, 5, 6, 7, 8, 9 };
	auto b = a;

	SubsumptionSolver solver{ 4, false };
	auto result = solver.Solve(a, b);
}