//	kNetMsg_CreatePhysicalEntity.cpp: senders of the message that creates a physical entity.
// Unit:      unsorted/kNetMsg_CreatePhysicalEntity.cpp
// Functions: 0x0060e9fa to 0x0060f17f, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"

// HYPOTHESIS: the position of the new entity; the parameter's type is unknown. The callee pops
// its arguments and the callers here never set ecx, so it stands as a stdcall.
tPoint3 __stdcall fn_0060f2d9(int param_1);

// HYPOTHESIS: the symbol table calls the functions below the message's destructor, but each only
// builds the message as a local. They end in ret 4 and never read ecx, so they stand as stdcalls.

// FUNCTION: STARFLEETOP 0x0060e9fa
void __stdcall fn_0060e9fa(int param_1)
{
	tPoint3 position = fn_0060f2d9(param_1);
	kNetMsg_CreatePhysicalEntity msg;
	msg.field_0x4 = ((tEntityMgr &) gObject_008e1060).mGetNextHostID();
	msg.field_0x8 = 9;
	msg.field_0xc = position;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ea62
void __stdcall fn_0060ea62(int param_1)
{
	tPoint3 position = fn_0060f2d9(param_1);
	kNetMsg_CreatePhysicalEntity msg;
	msg.field_0x4 = ((tEntityMgr &) gObject_008e1060).mGetNextHostID();
	msg.field_0x8 = 10;
	msg.field_0xc = position;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060eee6
void __stdcall fn_0060eee6(int param_1)
{
	tPoint3 position = fn_0060f2d9(param_1);
	kNetMsg_CreatePhysicalEntity msg;
	msg.field_0x4 = ((tEntityMgr &) gObject_008e1060).mGetNextHostID();
	msg.field_0x8 = 19;
	msg.field_0xc = position;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}
