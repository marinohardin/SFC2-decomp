// Unit:      unsorted/tNetMsg_kEnableShipModeChange.cpp
// Functions: 0x0043c56c to 0x0043c60e, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"
#include "unsorted/fn_00510a85_object.h"

extern double g_0090bef0;

// HYPOTHESIS: the member names; the message's class is named by the vtable it stores.
struct tNetMsg_kEnableShipModeChange : public tNetMsg
{
	virtual const tNetMsg::tMapItem *mGetMap(void) const;

	int field_4;	// the mode
	bool field_8;	// on or off
};

// HYPOTHESIS: a helm officer's member under the class its caller (0x004bb664) uses; the symbol
// table's name, a destructor of the message, does not fit a function with an argument.
// FUNCTION: STARFLEETOP 0x0043c56c
void tObject_0043c0f2::fn_0043c56c(int param_1)
{
	tEntityShip *ship = (tEntityShip *)((tHelmOfficerSystem *)this)->vfunction33();
	if (ship && ship->field_ad4 && !ship->field_ad4->vfunction43())
	{
		tNetMsg_kEnableShipModeChange msg;
		msg.field_4 = 10;
		msg.field_8 = *(bool *)&param_1;
		gNetControl.mQueueMsg(&msg, 0x10, ship->fID, 0.0);
	}
}

// FUNCTION: STARFLEETOP 0x0043c5ca
void tHelmOfficerSystem::fn_0043c5ca()
{
	double time = g_0090bef0;
	field_f0 = time + 0.5;
	field_2c->vfunction108();
	field_f8 = 0;
	if (vfunction35())
		g_p0096d5d8->fn_00510a85(0xe);
}

// HYPOTHESIS: taken to be the helm officer's, as the two before it are.
// FUNCTION: STARFLEETOP 0x0043c60e
void tHelmOfficerSystem::fn_0043c60e(char param_1)
{
	tEntityShip *ship = (tEntityShip *)vfunction33();
	if (ship)
	{
		tNetMsg_kEnableShipModeChange msg;
		msg.field_4 = 0;
		msg.field_8 = *(bool *)&param_1;
		gNetControl.mQueueMsg(&msg, 0x10, ship->fID, 500.0);
	}
}
