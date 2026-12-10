//	tCommandHelmPatrol.cpp: tCommandHelmPatrol, a command derived from tShipCommand.
// Evidence:  class (RTTI; original file unknown)

#include "unsorted/tShipCommand.h"
#include "Tiger/tvectormath.h"

class tCommandHelmPatrol : public tShipCommand
{
public:
	// 0x00524613, called out of line by the clone.
	// HYPOTHESIS: it may be the compiler's own; the members it copies are not recovered.
	tCommandHelmPatrol(const tCommandHelmPatrol &param_1);
	tCommandHelmPatrol(int param_1, int param_2, unsigned char param_3, const tPoint3 *param_4);
	virtual int vfunction1();               // 0x005245d9, clones the command

	int field_10;                           // +0x10, the second constructor argument
	unsigned char field_14;                 // +0x14, the number of points, at most 10
	tPoint3 field_15[10];                   // +0x15. HYPOTHESIS: the patrol's points (12 bytes each)
};

// FUNCTION: STARFLEETOP 0x00524577
tCommandHelmPatrol::tCommandHelmPatrol(int param_1, int param_2, unsigned char param_3, const tPoint3 *param_4)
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

// Last in the file, as in the shared headers.
typedef char tCommandHelmPatrol_size_is_0x90[ sizeof( tCommandHelmPatrol ) == 0x90 ? 1 : -1 ];
