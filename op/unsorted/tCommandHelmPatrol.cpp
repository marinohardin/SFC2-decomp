//	tCommandHelmPatrol.cpp: tCommandHelmPatrol, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"
#include "Tiger/tvectormath.h"

#include "unsorted/tCommandHelmPatrol.h"
// The class that stood here is in that header; the blank lines keep the line numbers.











// FUNCTION: STARFLEETOP 0x00524577
tCommandHelmPatrol::tCommandHelmPatrol(int param_1, float param_2, unsigned char param_3, const tPoint3 *param_4)
	: tShipCommand(2, param_1)
{
	field_10 = param_2;
	field_14 = param_3;
	if (field_14 > 10)
		field_14 = 10;
	for (int i = 0; i < field_14; i++)
		field_15[i] = param_4[i];
}

// FUNCTION: STARFLEETOP 0x005245d9
int tCommandHelmPatrol::vfunction1()
{
	return (int)new tCommandHelmPatrol(*this);
}

// FUNCTION: STARFLEETOP 0x00524613 ??0tCommandHelmPatrol@@QAE@ABV0@@Z

// Last in the file, as in the shared headers.
typedef char tCommandHelmPatrol_size_is_0x90[ sizeof( tCommandHelmPatrol ) == 0x90 ? 1 : -1 ];
