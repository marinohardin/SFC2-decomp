//	kNetMsg_CreatePhysicalEntity.cpp: the senders of kNetMsg_CreatePhysicalEntity, one for each kind
//	of object on the mission map.
// Unit:      unsorted/kNetMsg_CreatePhysicalEntity.cpp
// Functions: 0x0060e9fa to 0x0060f17f, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tNetControl.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: field_0x8 is the kind of entity to create; the names of the kinds are unknown.
// MATCH-ONLY: in each sender the point is copied x, z, y, with the message declared before the
// last one; a plain copy stores y before z, and the message's vtable after both.

// FUNCTION: STARFLEETOP 0x0060ec0a
void tMissionMap::fn_0060ec0a(int param_1, tMapPoint aSquare)
{
	tPoint3 location = fn_0060f2d9(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 14;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ec84
void tMissionMap::fn_0060ec84(int param_1, tMapPoint aSquare)
{
	tPoint3 location = fn_0060f2d9(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 15;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ecfe
void tMissionMap::fn_0060ecfe(int param_1, tMapPoint aSquare)
{
	tPoint3 location = fn_0060f2d9(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 16;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ed78
void tMissionMap::fn_0060ed78(int param_1, tMapPoint aSquare)
{
	tPoint3 location = fn_0060f2d9(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 17;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060edf2
void tMissionMap::fn_0060edf2(int param_1, tMapPoint aSquare)
{
	tPoint3 location = fn_0060f2d9(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 6;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ee6c
void tMissionMap::fn_0060ee6c(int param_1, tMapPoint aSquare)
{
	tPoint3 location = fn_0060f2d9(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 11;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}
