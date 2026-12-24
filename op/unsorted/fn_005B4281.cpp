// Unit:      unsorted/fn_005B4281.cpp
// Functions: 0x005b4281 to 0x005b431c, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tAICharacterParameters.h"

#include <algorithm>

// The library's _Iter_swap (<algorithm>), called by the random_shuffle helper 0x005b4194.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x005b4281
template<> void _Iter_swap( tAICharacterParameters* _X, tAICharacterParameters* _Y, tAICharacterParameters* )
{
	tAICharacterParameters _Tmp = *_X;
	*_X = *_Y, *_Y = _Tmp;
}
};
