// Unit:      unsorted/fn_00464911.cpp
// Functions: 0x00464911 to 0x00464be8, 5 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004635ea_Object.h"

// HYPOTHESIS: a 0x100-byte record ordered as fn_004635ea_Object (the calls go to its operator<);
// the linker may have folded the comparisons of two record types.
struct fn_00464ae0_record
{
	bool operator<(const fn_00464ae0_record& other) const
	{
		return m00 < other.m00;
	}

	fn_004635ea_Object m00;
	char m50[0x100 - 0x50];
};

// HYPOTHESIS: the standard library's median of three, instantiated for this record.
// FUNCTION: STARFLEETOP 0x00464ae0
fn_00464ae0_record fn_00464ae0(fn_00464ae0_record a, fn_00464ae0_record b, fn_00464ae0_record c)
{
	if (a < b)
		return (b < c ? b : a < c ? c : a);
	else
		return (a < c ? a : b < c ? c : b);
}

#include <algorithm>

// HYPOTHESIS: the library's _Unguarded_partition (<algorithm>), instantiated for this record.
// MATCH-ONLY: written as a specialization so its body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x00464b6a
template<> fn_00464ae0_record* _Unguarded_partition( fn_00464ae0_record* _F, fn_00464ae0_record* _L, fn_00464ae0_record _Piv )
	{for (; ; ++_F)
		{for (; *_F < _Piv; ++_F)
			;
		for (; _Piv < *--_L; )
			;
		if (_L <= _F)
			return (_F);
		iter_swap(_F, _L); }}
}
