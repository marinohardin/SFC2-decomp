//	tCommandHelmFireProbe.cpp: tCommandHelmFireProbe, a command derived from tShipAction.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tCommandHelmFireProbe.h"

// FUNCTION: STARFLEETOP 0x005241d2 ??_GtCommandHelmFireProbe@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x005247ee
tCommandHelmFireProbe::tCommandHelmFireProbe(int param_1, int param_2)
	: tShipAction(0x11, param_1), field_10(param_2)
{
}

// FUNCTION: STARFLEETOP 0x0052480f
int tCommandHelmFireProbe::vfunction1()
{
	return (int)new tCommandHelmFireProbe(*this);
}
