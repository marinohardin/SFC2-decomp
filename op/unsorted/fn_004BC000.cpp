#include <new>
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"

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
