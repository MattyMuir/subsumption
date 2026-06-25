#pragma once
#include <sortnetutils.h>

#include "SubsumptionResult.h"

class NaiveSolver
{
public:
	NaiveSolver(const OutputSet& a_, const OutputSet& b_, uint8_t n_);

	SubsumptionResult Solve();

protected:
	OutputSet a, b;
	uint8_t n;
};