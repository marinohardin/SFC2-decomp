//	Free and unattributed functions of the 4 KB page at 0x00422000 whose unit is not known.
// Evidence:  page (op/UNITS.tsv); original file unknown.

#include "unsorted/tEntity.h"

// HYPOTHESIS: the ship's current position; +0x34 is tEntity's fCurrPos.
// MATCH-ONLY: tObject_0042496f declares no members, so the offset is written out.
// FUNCTION: STARFLEETOP 0x00422cba
tPoint3 &tObject_0042496f::fn_00422cba()
{
	return *(tPoint3 *)((char *)this + 0x34);
}
