// Unit:      unsorted/fn_005B0000.cpp
// Functions: 0x005b004c to 0x005b0439, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005aeb4d_element.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"

#include <algorithm>
#include <string>

// The library's _Iter_swap (<algorithm>) over the 0x20-byte elements of 0x005afb2f.
// HYPOTHESIS: fn_005aeb4d_element and fn_005bb6fc_element are taken to be one class: the copy
// is built by the first one's copy constructor (0x005aeb4d) and assigned by the second one's
// operator= (0x005afa7b).
// MATCH-ONLY: written as a specialization so the body sits in this unit; the casts name the
// two halves of the class.
namespace std
{
// FUNCTION: STARFLEETOP 0x005b00af
template<> void _Iter_swap( fn_005bb6fc_element* _X, fn_005bb6fc_element* _Y, fn_005bb6fc_element* )
{
	fn_005aeb4d_element _Tmp = *(fn_005aeb4d_element*)_X;
	*_X = *_Y, *_Y = *(fn_005bb6fc_element*)&_Tmp;
}

// The same helper over points.
// FUNCTION: STARFLEETOP 0x005b035a
template<> void _Iter_swap( tHexPoint* _X, tHexPoint* _Y, tHexPoint* )
{
	tHexPoint _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}

// The same helper over characters.
// FUNCTION: STARFLEETOP 0x005b03a5
template<> void _Iter_swap( tServCharacter* _X, tServCharacter* _Y, tServCharacter* )
{
	tServCharacter _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}
};

// HYPOTHESIS: a global std::string at 0x00c38818; its name is not known.
// FUNCTION: STARFLEETOP 0x005b0439
// FUNCTION: STARFLEETOP 0x005b0406
std::string g_00c38818 = "MetaViewPortHandlerNameC";
