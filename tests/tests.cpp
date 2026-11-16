#include <print>
#include <charconv>

#include <subsumption.h>

#define ERROR(fmt, ...) { std::println(stderr, fmt, __VA_ARGS__); return 1; }

int RunTest()
{
	return 0;
}

int main(int argc, char** argv)
{
	// Check number of arguments is correct
	if (argc != 2)
		ERROR("Test must have exactly one extra argument");

	// Parse text index
	std::string arg{ argv[1] };
	size_t testIdx;
	auto convRes = std::from_chars(arg.data(), arg.data() + arg.size(), testIdx);
	if (convRes.ec != std::errc())
		ERROR("Test index could not be parsed");

	switch (testIdx)
	{
	case 0: return RunTest();
	case 1: return RunTest();
	default: ERROR("Invalid test index");
	}
}