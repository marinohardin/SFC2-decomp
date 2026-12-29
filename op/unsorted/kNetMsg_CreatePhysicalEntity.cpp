//	kNetMsg_CreatePhysicalEntity.cpp: the senders of kNetMsg_CreatePhysicalEntity, one for each kind
//	of object on the mission map.
// Unit:      unsorted/kNetMsg_CreatePhysicalEntity.cpp
// Functions: 0x0060e9fa to 0x0060f17f, 15 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: the message's inline destructor, which 0x0060efbb has expanded.
#define CREATE_SHIP_INLINE_DTOR
#define tMissionMap_fn_0060efbb
#include <string.h>
#include <string>
// The library's compare that 0x0060efbb calls is specialized in unsorted/fn_004067db_compare.h.
template<> int std::string::compare(size_type _P0, size_type _N0, const char* _S, size_type _M) const;

#include "Tiger/tgStrMgr.h"
#include "Tiger/tstring.h"
#include "unsorted/fn_0040a621_List.h"
#include "unsorted/fn_00424d28_class.h"
#include "unsorted/kNetMsg_CreatePhysicalEntity.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tMapInfo.h"
#include "unsorted/tMissionMap.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

// HYPOTHESIS: the position of the new entity; the parameter's type is unknown. The callee pops
// its arguments and the callers here never set ecx, so it stands as a stdcall.
tPoint3 __stdcall dc_ConvertSquareToLocation(int param_1);

// HYPOTHESIS: the symbol table calls the functions below the message's destructor, but each only
// builds the message as a local. They end in ret 4 and never read ecx, so they stand as stdcalls.

// FUNCTION: STARFLEETOP 0x0060e9fa
void __stdcall fn_0060e9fa(int param_1)
{
	tPoint3 position = dc_ConvertSquareToLocation(param_1);
	kNetMsg_CreatePhysicalEntity msg;
	msg.field_0x4 = ((tEntityMgr &) gObject_008e1060).mGetNextHostID();
	msg.field_0x8 = 9;
	msg.field_0xc = position;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ea62
void __stdcall fn_0060ea62(int param_1)
{
	tPoint3 position = dc_ConvertSquareToLocation(param_1);
	kNetMsg_CreatePhysicalEntity msg;
	msg.field_0x4 = ((tEntityMgr &) gObject_008e1060).mGetNextHostID();
	msg.field_0x8 = 10;
	msg.field_0xc = position;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

extern tEntityMgr g_008e1060;

// HYPOTHESIS: field_0x8 is the kind of entity to create; the names of the kinds are unknown.
// MATCH-ONLY: in each sender the point is copied x, z, y, with the message declared before the
// last one; a plain copy stores y before z, and the message's vtable after both.

// FUNCTION: STARFLEETOP 0x0060eaca
void tMissionMap::dc_SendCreateAsteroidAndDustCloud(int kind, tMapPoint aSquare)	// for kObjectAsteroid; also sends kind 11, the dust cloud
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = kind;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 11;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060eb88
void tMissionMap::dc_SendCreateBlackHole(int param_1, tMapPoint aSquare)	// for kObjectBlackHole
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 8;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
	fBlackHoleMap = 1;
}

// FUNCTION: STARFLEETOP 0x0060ec0a
void tMissionMap::dc_SendCreateWormHole(int param_1, tMapPoint aSquare)	// for kObjectWormHole
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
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
void tMissionMap::dc_SendCreateFissure(int param_1, tMapPoint aSquare)	// for kObjectFissure
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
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
void tMissionMap::dc_SendCreateOrganian(int param_1, tMapPoint aSquare)	// for kObjectOrganian
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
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
void tMissionMap::dc_SendCreatePulsar(int param_1, tMapPoint aSquare)	// for kObjectPulsar
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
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
void tMissionMap::dc_SendCreateCorpse(int param_1, tMapPoint aSquare)	// for kObjectCorpse
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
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
void tMissionMap::dc_SendCreateDustCloud(int param_1, tMapPoint aSquare)	// for kObjectDustCloud
{
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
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

// FUNCTION: STARFLEETOP 0x0060eee6
void __stdcall dc_SendCreateIonStorm(int param_1)	// for kObjectIonStorm
{
	tPoint3 position = dc_ConvertSquareToLocation(param_1);
	kNetMsg_CreatePhysicalEntity msg;
	msg.field_0x4 = ((tEntityMgr &) gObject_008e1060).mGetNextHostID();
	msg.field_0x8 = 19;
	msg.field_0xc = position;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}

// FUNCTION: STARFLEETOP 0x0060ef4e
void tMissionMap::dc_AddShipEnd(int a1, tMapPoint aSquare)	// for kObjectShipEnd
{
	a1 -= 0x20;
	fInfo->field_1e8[a1]++;
	fInfo->field_08[a1] = dc_ConvertSquareToLocation(aSquare);
}

// MATCH-ONLY: the slots of the object at 0x00967af4 as this function calls them. The header's
// class gives slot 2 no parameter, and changing it there moves code in other units.
class fn_0060ef9c_type
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3(int a1);
	virtual bool vfunction4();
};
extern class fn_00967af4_type *g_00967af4;

// HYPOTHESIS: neither argument is read and ecx is not either, so it stands as a stdcall.
// FUNCTION: STARFLEETOP 0x0060ef9c
void __stdcall fn_0060ef9c(int, tMapPoint)
{
	if (!((fn_0060ef9c_type *)g_00967af4)->vfunction4())
		((fn_0060ef9c_type *)g_00967af4)->vfunction3(1);
}

extern fn_0040a621_List g_008949a0;
extern tStrMgrCore g_008f5118;

// FUNCTION: STARFLEETOP 0x0060efbb
void tMissionMap::dc_SendCreateShip(std::string aName, tMapPoint aSquare)
{
	int id = g_008e1060.mGetNextHostID();
	tShipSpecs specs;
	tNetMsg_kCreateShipFromSpec msg;
	if (aName.compare("") == 0)
		return;
	bool known = g_008949a0.dc_FindShipSpecs(aName.c_str(), &specs);
	if (known && gNetControl.fn_004317c3())
	{
		msg.field_0x4 = dc_ConvertSquareToLocation(aSquare);
		msg.field_0x1c = 0;
		msg.field_0x20 = id;
		msg.field_0x40 = 0;
		msg.field_0x44 = -1;
		tString name(*reinterpret_cast<fn_00424d28_class &>(g_008f5118).fn_00424d46(specs.m_14));
		name.mEndStrAt(0x1f);
		strncpy(msg.field_0x74, name.mCharStr(0), 0x20);
		specs.fn_00408ff5(&msg.field_0x24, 2);
		gNetControl.mQueueMsg(&msg, 0xd, -1, 0.0);
	}
}

// FUNCTION: STARFLEETOP 0x0060f17f
void tMissionMap::dc_SendCreateSun(int param_1, tMapPoint aSquare)	// for kObjectSun
{
	fInfo->field_06++;
	tPoint3 location = dc_ConvertSquareToLocation(aSquare);
	tPoint3 point;
	point.x = location.x;
	point.z = location.z;
	kNetMsg_CreatePhysicalEntity msg;
	point.y = location.y;
	msg.field_0x4 = g_008e1060.mGetNextHostID();
	msg.field_0x8 = 7;
	msg.field_0xc = point;
	gNetControl.mQueueMsg(&msg, 10, gNetControl.fn_00431c79(), -1, 0.0);
}
