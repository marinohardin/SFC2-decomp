#include <new>
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetMsg_kMoveTo.h"
#include "unsorted/tApplication.h"
#include "unsorted/tAIHelmOfficer.h"

extern tEntityMgr g_008e1060;

short ArcTangent(float x, float y);

using namespace tState_Namespace_Tactical;

// HYPOTHESIS: the object holds a count and two separately allocated buffers.
struct fn_004bc256_fields
{
    int field_00;
    void *field_04;
    void *field_08;
};

// FUNCTION: STARFLEETOP 0x004bc256
void __fastcall fn_004bc256(void *self)
{
    fn_004bc256_fields *p = (fn_004bc256_fields *)self;
    p->field_00 = 0;
    if (p->field_04) {
        operator delete(p->field_04);
        p->field_04 = 0;
    }
    if (p->field_08) {
        operator delete(p->field_08);
        p->field_08 = 0;
    }
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bc550 is not defined in a unit yet.
void fn_004bc550();

// FUNCTION: STARFLEETOP 0x004bc544
void fn_004bc544()
{
	atexit(fn_004bc550);
}

// FUNCTION: STARFLEETOP 0x004bc5fc
void tState_Tactical::fn_004bc5fc(int param_1)
{
	tEntity *ship = g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
	if (ship && field_258)
	{
		tPoint3 direction = field_24c - ship->fCurrPos;
		direction.mNormalize();
		short heading = ArcTangent(direction.x, direction.y) & 0x1fff;
		tNetMsg_kMoveInDirection msg;
		msg.field_0x4 = heading;
		msg.field_0x6 = 0;
		((tEntityShip *)ship)->fn_00414bfa(&msg);
	}
}

extern bool g_0091a1cc;
extern double g_0091a1d0;	// HYPOTHESIS: the "OrderDelay" setting, read once

// HYPOTHESIS: the analysis named it for the message it builds; it hands its argument's two longs
// at +0x18 and +0x1c to 0x004bc55a, as 0x004b35db does.
// FUNCTION: STARFLEETOP 0x004bc846
void tState_Tactical::fn_004bc846(long *event)
{
	if (!g_0091a1cc)
	{
		g_0091a1d0 = (unsigned long)g_p008cc580->vfunction5("UI", "OrderDelay", 0);
		g_0091a1cc = true;
	}
	if (g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity()))
	{
		tPoint3 point;
		if (fn_004bc55a(event[6], event[7], (char *)&point))
		{
			tID id = ((tObject_00525081 *)&g_008e1060)->fn_00525081();
			tNetMsg_kMoveTo msg;
			msg.field_4 = point;
			((tEntityShip *)g_008e1060.fn_0042496f(id))->fn_00414cad(&msg);
		}
	}
}
