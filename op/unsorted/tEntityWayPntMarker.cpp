//	tEntityWayPntMarker.cpp: tEntityWayPntMarker, the way point marker entity.

#include "Source/network/NetMsgClass.h"
#include "unsorted/tEntityWayPntMarker.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tObject_0040ce21.h"

extern tEntityMgr g_008e1060;
// HYPOTHESIS: returns the object the entity draws, looked up by name, as tEntity_Mine's
// constructor uses it.
tObject_00413a8d_arg *fn_0042f39a(const char *aName);

// FUNCTION: STARFLEETOP 0x00410a4d
tEntityWayPntMarker::tEntityWayPntMarker()
{
	fProperties |= 1;
	fClassification |= 0x100;
	field_0x92 = 0;
	field_0x90 = 0;
	field_0x94 = 0;
	field_0x1b4 = field_0x1b8 = 0xc800;
	fn_00413a8d(fn_0042f39a("assets/models/xwp/xwp.mod"));
	tPoint3 pos(0.0f, 0.0f, 0.0f);
	fn_0041089e(&pos);
}

// FUNCTION: STARFLEETOP 0x00410af6
void tEntityWayPntMarker::vfunction4(tObject_00413ac3_arg *aObject)
{
	if (g_008e1060.fn_004235fa(fID))
		tPhysicalEntity::vfunction4(aObject);
}

// The destructor at 0x00410b19 stores the class's vtable and jumps to tPhysicalEntity's: the
// class adds nothing to destroy, and the deleting destructor calls it out of line, so the
// original defined it out of class with an empty body.
// FUNCTION: STARFLEETOP 0x00410ada
// FUNCTION: STARFLEETOP 0x00410b19
tEntityWayPntMarker::~tEntityWayPntMarker()
{
}

// FUNCTION: STARFLEETOP 0x00410b24
void tEntityWayPntMarker::vfunction5()
{
	if (!fIsAlive)
	{
		static tObject_0040ce21 marker("He's Dead Jim2");
	}
	else
	{
		fIsAlive = 0;
		if (g_008e1060.fn_004235fa(fID))
			gNetControl.mQueueMsg(0, tNetMsg::kKillEntity, fID, 0.0);
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00410b88 _$E3

// FUNCTION: STARFLEETOP 0x0043fa4a
int tEntityWayPntMarker::vfunction18()
{
	return 4;
}
