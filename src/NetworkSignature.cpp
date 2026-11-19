#include "NetworkSignature.h"

#include <algorithm>
#include <utility>
#include <cassert>

#define GET_REFS(prefix, obj)\
decltype(auto) prefix##numOutputs = obj.Get(NumOutputs)[0];\
decltype(auto) prefix##popcountSum = obj.Get(PopcountSum)[0];\
auto prefix##t2 = obj.Get(T2);\
[[maybe_unused]] auto prefix##t3z = obj.Get(T3z);\
[[maybe_unused]] auto prefix##t3o = obj.Get(T3o);\
auto prefix##t5 = obj.Get(T5);\
auto prefix##t6 = obj.Get(T6);\
auto prefix##t5c = obj.Get(T5c);

NetworkSignature::NetworkSignature(uint8_t n_)
	: n(n_) {}

static inline void AddBits(uint64_t* dst, uint64_t x, uint64_t n)
{
	for (uint64_t i = 0; i < n; i++)
		dst[i] += (x >> i) & 1ULL;
}

void NetworkSignature::Construct(const std::vector<uint64_t>& outputs, bool sorted_)
{
	// Allocate and zero-initialize memory
	sorted = sorted_;
	data = std::make_unique<size_t[]>(GetOffset(_SignatureTypeEnd));
	Initialize();

	// Get references to each signature type for readability
	GET_REFS(, (*this));

	// Compute all signatures
	numOutputs = outputs.size();
	for (uint64_t x : outputs)
	{
		uint64_t cluster = std::popcount(x);
		t2[cluster]++;
		t3z[cluster] |= ~x;
		t3o[cluster] |= x;

		// Increment t5c for all set bits in x
		AddBits(t5c.data() + cluster * n, x, n);
	}

	// Calculate t5 and t6 from t5c
	for (uint64_t cluster = 0; cluster <= n; cluster++)
	{
		for (uint64_t bi = 0; bi < n; bi++)
		{
			t5[bi] += t5c[cluster * n + bi];
			t6[bi] += cluster * t5c[cluster * n + bi];
		}
	}

	// Calculate popcountSum from t2
	for (uint64_t cluster = 0; cluster <= n; cluster++)
		popcountSum += cluster * t2[cluster];

	// Make t3o and t3z counts instead of masks
	for (uint8_t cluster = 0; cluster <= n; cluster++)
	{
		t3o[cluster] = std::popcount(t3o[cluster]);
		t3z[cluster] &= ((1ULL << n) - 1);
		t3z[cluster] = std::popcount(t3z[cluster]);
	}
		

	// Sort T5, T6, and T5c if requested
	if (sorted)
	{
		std::ranges::sort(t5);
		std::ranges::sort(t6);
		for (uint8_t cluster = 0; cluster <= n; cluster++)
			std::sort(t5c.data() + cluster * n, t5c.data() + (cluster + 1) * n);
	}
}

void NetworkSignature::Free()
{
	data.reset();
}

bool NetworkSignature::IsFreed() const
{
	return !data;
}

bool NetworkSignature::operator>(const NetworkSignature& other) const
{
	assert(sorted);

	// Get references to each signature type for readability
	GET_REFS(a, (*this));
	GET_REFS(b, other);

	// Initial comparisons
	if (anumOutputs > bnumOutputs) return true;
	for (uint8_t cluster = 0; cluster <= n; cluster++)
	{
		if (at2[cluster] > bt2[cluster]) return true;
		if (at3z[cluster] > bt3z[cluster]) return true;
		if (at3o[cluster] > bt3o[cluster]) return true;
	}

	// T5
	for (uint8_t bi = 0; bi < n; bi++)
	{
		if (at5[bi] > bt5[bi]) return true;
		if (anumOutputs - at5[bi] > bnumOutputs - bt5[bi]) return true;
	}

	// T6
	for (uint8_t bi = 0; bi < n; bi++)
	{
		if (at6[bi] > bt6[bi]) return true;
		if (apopcountSum - at6[bi] > bpopcountSum - bt6[bi]) return true;
	}

	// T5c
	for (uint8_t cluster = 0; cluster <= n; cluster++)
	{
		for (uint8_t bi = 0; bi < n; bi++)
		{
			if (at5c[cluster * n + bi] > bt5c[cluster * n + bi]) return true;
			if (at2[cluster] - at5c[cluster * n + bi] > bt2[cluster] - bt5c[cluster * n + bi]) return true;
		}
	}

	return false;
}

// Returns a mask with zeros when (a > b)
static inline uint64_t CompMask(uint64_t a, std::span<const uint64_t> b)
{
	size_t n = b.size();

	uint64_t mask = 0;
	for (size_t i = 0; i < n; i++)
	{
		uint64_t bit = (a > b[i]);
		mask |= bit << i;
	}

	return ~mask;
}

// Returns a mask with zeros when (aOff - a > bOff - b)
static inline uint64_t CompMaskInv(uint64_t a, std::span<const uint64_t> b, uint64_t aOff, uint64_t bOff)
{
	size_t n = b.size();

	uint64_t mask = 0;
	for (size_t i = 0; i < n; i++)
	{
		uint64_t bit = ((aOff - a) > (bOff - b[i]));
		mask |= bit << i;
	}

	return ~mask;
}

std::vector<uint64_t> NetworkSignature::GetDomains(const NetworkSignature& src, const NetworkSignature& dst)
{
	assert(!src.sorted && !dst.sorted);

	// Get references to each signature type for readability
	uint8_t n = src.n;
	GET_REFS(src, src);
	GET_REFS(dst, dst);

	std::vector<uint64_t> domains(n, (1ULL << n) - 1);
	for (uint8_t src = 0; src < n; src++)
	{
		// T5
		domains[src] &= CompMask(srct5[src], dstt5);
		domains[src] &= CompMaskInv(srct5[src], dstt5, srcnumOutputs, dstnumOutputs);

		// T6
		domains[src] &= CompMask(srct6[src], dstt6);
		domains[src] &= CompMaskInv(srct6[src], dstt6, srcpopcountSum, dstpopcountSum);

		// T5c
		for (uint8_t cluster = 0; cluster <= n; cluster++)
		{
			std::span<const uint64_t> srcCluster = srct5c.subspan(cluster * n, n);
			std::span<const uint64_t> dstCluster = dstt5c.subspan(cluster * n, n);
			domains[src] &= CompMask(srcCluster[src], dstCluster);
			domains[src] &= CompMaskInv(srcCluster[src], dstCluster, srct2[cluster], dstt2[cluster]);
		}
	}

	return domains;
}

size_t NetworkSignature::GetSize(SignatureType sig) const
{
	switch (sig)
	{
	case NumOutputs:	return 1;
	case PopcountSum:	return 1;
	case T2:			return n + 1;
	case T3z:			return n + 1;
	case T3o:			return n + 1;
	case T5:			return n;
	case T6:			return n;
	case T5c:			return (n + 1) * n;
	default: std::unreachable();
	}
}

size_t NetworkSignature::GetOffset(SignatureType sig) const
{
	size_t offset = 0;
	for (size_t sigType = 0; sigType < sig; sigType++)
		offset += GetSize((SignatureType)sigType);
	return offset;
}

std::span<uint64_t> NetworkSignature::Get(SignatureType sig)
{
	return { data.get() + GetOffset(sig), GetSize(sig) };
}

std::span<const uint64_t> NetworkSignature::Get(SignatureType sig) const
{
	return { data.get() + GetOffset(sig), GetSize(sig) };
}

void NetworkSignature::Initialize()
{
	for (size_t sigType = 0; sigType < _SignatureTypeEnd; sigType++)
	{
		std::span<uint64_t> sig = Get((SignatureType)sigType);
		std::ranges::fill(sig, 0);
	}
}