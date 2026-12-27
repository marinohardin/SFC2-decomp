// Unit:      unsorted/fn_0043C653.cpp
// Functions: 0x0043c653 to 0x0043c722, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/fn_0043c6a2_owner.h"
#include "unsorted/tHelmOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kBreakDown.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tNetMsg_kEnableShipModeChange.h"

// HYPOTHESIS: what slot 7 of a ship returns, as 0x0043c6d6 uses it: only slot 3 is known.
class fn_0043c6d6_target
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3();
	virtual void vfunction4(int param_1);
};

// FUNCTION: STARFLEETOP 0x0043c653
void tHelmOfficerSystem::fn_0043c653(char param_1)
{
	tNetMsg_kBreakDown msg;
	msg.field_4 = *(short *)((char *)vfunction33() + 0x90);
	msg.field_6 = param_1;
	gNetControl.mQueueMsg(&msg, 3, vfunction37(), 0.0);
}

// FUNCTION: STARFLEETOP 0x0043c6a2
void fn_0043c6a2_owner::fn_0043c6a2()
{
	m_fc = 0;
}

// FUNCTION: STARFLEETOP 0x0043c6aa
void tHelmOfficerSystem::fn_0043c6aa()
{
	field_fc = 3;
}

// FUNCTION: STARFLEETOP 0x0043c6b5
void tHelmOfficerSystem::fn_0043c6b5()
{
	field_fc = 1;
}

// FUNCTION: STARFLEETOP 0x0043c6c0
void tHelmOfficerSystem::fn_0043c6c0()
{
	field_fc = 2;
}

// FUNCTION: STARFLEETOP 0x0043c6cb
void tHelmOfficerSystem::fn_0043c6cb()
{
	field_fc = 4;
}

// FUNCTION: STARFLEETOP 0x0043c6d6
void tHelmOfficerSystem::fn_0043c6d6()
{
	tEntityShip *ship = (tEntityShip *)vfunction33();
	tNetMsg_kMoveInDirection msg(-1, 0);
	fn_0043c6d6_target *target = (fn_0043c6d6_target *)ship->vfunction8();
	if (target)
		target->vfunction4(0);
	((tEntityShip *)vfunction33())->fn_00414bfa(&msg);
}

// HYPOTHESIS: a helm officer's member under the class its caller (0x004bb553) uses, as
// 0x0043c56c is.
// FUNCTION: STARFLEETOP 0x0043c722
void tObject_0043c0f2::fn_0043c722()
{
	tHelmOfficerSystem *helm = (tHelmOfficerSystem *)this;
	if (helm->field_b1 || !helm->field_b2)
	{
		tEntityShip *ship = (tEntityShip *)helm->vfunction33();
		if (ship)
		{
			tNetMsg_kEnableShipModeChange msg;
			msg.field_4 = 6;
			msg.field_8 = !helm->field_b1;
			gNetControl.mQueueMsg(&msg, 0x10, ship->fID, 0.0);
		}
	}
}
