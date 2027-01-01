// Unit:      unsorted/fn_00744000.cpp
// Functions: 0x00744016 to 0x00744fd4, 33 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_00744a09_pool.h"

// HYPOTHESIS: the non-member concatenation builds a character then appends the name.
inline DName operator+(char lead, const DName &name)
{
	return DName(lead) + name;
}

inline DName operator+(int status, const DName &name)
{
	return DName(status) + name;
}

// FUNCTION: STARFLEETOP 0x00744016
DName fn_00744016(const DName &prefix, const DName &name,
	int pointer)
{
	if (*g_00c800fc) {
		if ((*g_00c800fc >= '6' && *g_00c800fc <= '9') || *g_00c800fc == '_') {
			DName result(pointer ? '*' : '&');
			if (!prefix.fn_00744d09() && (name.fn_00744d09() || !name.flag4))
				result += prefix;
			if (!name.fn_00744d09())
				result += name;
			return fn_00743cb0(result);
		} else {
			DName indirect = fn_0074414b(name, pointer ? '*' : '&', prefix, 0);
			return fn_0074454d(indirect, pointer);
		}
	} else {
		DName result(2);
		result.fn_00744f6f(pointer ? '*' : '&');
		if (!prefix.fn_00744d09())
			result += prefix;
		if (!name.fn_00744d09()) {
			if (!prefix.fn_00744d09())
				result.fn_00744f6f(' ');
			result += name;
		}
		return result;
	}
}
