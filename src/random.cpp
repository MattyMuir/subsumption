#include "random.h"

#include <fstream>
#include <random>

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