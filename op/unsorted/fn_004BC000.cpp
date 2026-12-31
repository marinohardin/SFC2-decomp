#include <new>
#include <math.h>
#include <stdlib.h>
#include "unsorted/tNetMsg_kMoveInDirection.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetMsg_kMoveTo.h"
#include "unsorted/tApplication.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_0069B000.h"
#include "unsorted/fn_004bc3e1_owner.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/fn_004bcf06_owner.h"
#include "unsorted/tObject_00918888.h"
#include "unsorted/fn_004b2cd3_View.h"
#include "unsorted/fn_004b550b_owner.h"
#include "unsorted/fn_00496330_object.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tWeaponsOfficerSystem.h"

extern tEntityMgr g_008e1060;
extern fn_004bcf06_owner g_0091a0d0;

short ArcTangent(float x, float y);

void fn_004bbd5e();
char fn_0046a75b(unsigned int);
bool fn_004d31b2(long arg1, long arg2);

using namespace tState_Namespace_Tactical;

namespace tState_Namespace_Tactical
{
// Points the camera at the next entity after its target that 0x004249c0 accepts and whose
// classification has bit 3 clear; at the end of the list 0x004bbd5e starts again from the head.
// HYPOTHESIS: the object at 0x00918888 is the camera manager, as slot 1 of this class has it.
// FUNCTION: STARFLEETOP 0x004bc197
void tState_Tactical::fn_004bc197()
{
	tEntity *entity = g_008e1060.mFindID(((tCameraMgr *)gObject_00918888)->vfunction16());
	if (entity)
	{
		for (entity = entity->fPrev; entity; entity = entity->fPrev)
		{
			if (entity->fn_0041045f())
				break;
			tEntity *other = g_008e1060.fn_004249c0(entity);
			if (other && !(other->fClassification & 8))
			{
				((tCameraMgr *)gObject_00918888)->vfunction15(other->fID);
				break;
			}
		}
		if (!entity)
			fn_004bbd5e();
	}
	else
	{
		((fn_004b550b_owner *)field_244)->fn_004b5513();
		((fn_004b550b_owner *)field_244)->fn_004b550b();
		fn_004bbd5e();
	}
}
}

// HYPOTHESIS: the object holds a count and two separately allocated buffers.
struct fn_004bc256_fields
{
    int field_00;
    void *field_04;
    void *field_08;
};

// MATCH-ONLY: the original registers an empty destructor at exit for these global matrices, while
// fn_004bc3e1 below has local matrices with none; the tvectormath_destructor switch would give the
// locals one too, so the destructor is on a class of the globals only.
class fn_004bc233_Matrix : public tMatrix
{
public:
	~fn_004bc233_Matrix() {}
};

// HYPOTHESIS: a global tMatrix at 0x0091a088; its name is not known.
// FUNCTION: STARFLEETOP 0x004bc233
// FUNCTION: STARFLEETOP 0x004bc244
fn_004bc233_Matrix gMatrix_0091a088;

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

// FUNCTION: STARFLEETOP 0x004bc282
void fn_004bc256_List::fn_004bc282( float range, int count )
{
	fn_004bc256( this );
	field_04 = new tPoint3[count];
	// HYPOTHESIS: allocated as plain words; the original makes no null test here, which a
	// vector new of tGLRgbQuad (declared with a constructor) would.
	field_08 = (tGLRgbQuad *)new unsigned long[count];
	field_00 = count;
	for ( int i = 0; i < count; i++ )
	{
		double angle = frand() * kPi * 2.0;
		double z = frand() * 2.0 - 1.0;
		double radius = sqrt( 1.0 - z * z );
		field_04[i].x = cos( angle ) * range * radius;
		field_04[i].y = sin( angle ) * range * radius;
		field_04[i].z = range * z;

		unsigned int shade = rand() & 0xff;
		while ( shade <= 8 )
			shade = rand() & 0xff;
		field_08[i].field_0x01 = shade;
		field_08[i].field_0x03 = 0xff;
		int tint = rand();
		if ( ( tint & 0x3f ) == 0 )
		{
			unsigned int bright = shade + 0x10;
			if ( bright > 0xff )
				bright = 0xff;
			field_08[i].field_0x00 = bright;
		}
		else
			field_08[i].field_0x00 = shade;
		if ( ( tint & 0xff ) == 0 )
			field_08[i].field_0x02 = 0xff;
		else
			field_08[i].field_0x02 = shade;
	}
}

extern float g_008535d8;	// HYPOTHESIS: scales the camera's translation while the points are drawn
extern fn_004bc233_Matrix gMatrix_0091a088;

// FUNCTION: STARFLEETOP 0x004bc3e1
void fn_004bc3e1_owner::fn_004bc3e1( int *param_1 )
{
	// HYPOTHESIS: the argument is the view, as in tState_Tactical::vfunction9, which passes it.
	tView3D *view = (tView3D *)param_1;
	if ( view )
	{
		unsigned int cullMode = view->mSetCullMode( 0 );
		unsigned int shadeMode = view->mSetShadeMode( 3 );
		const tMatrix &current = view->mGetCameraMtx();
		tMatrix saved = current;
		tMatrix camera = current;
		tMtx4x4 &m = camera.mGetMtx4x4();
		m[0][3] *= g_008535d8;
		m[1][3] *= g_008535d8;
		m[2][3] *= g_008535d8;
		view->mSetCameraMtx( camera );
		view->mSetModelMtx( gMatrix_0091a088 );
		if ( view->mBeginPrimitive( (ePrimitiveType)0 ) )
		{
			tPoint3 *point = field_04;
			int count = field_00;
			tGLRgbQuad *color = field_08;
			view->mPrimitiveTexID( 0 );
			for ( int i = 0; i < count; i++ )
			{
				view->mVtxColor( *color );
				view->mVtxCoord( *point );
				point++;
				color++;
			}
			view->mEndPrimitive();
		}
		view->mSetCameraMtx( saved );
		view->mSetShadeMode( shadeMode );
		view->mSetCullMode( cullMode );
	}
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global tMatrix at 0x0091a188; its name is not known.
// FUNCTION: STARFLEETOP 0x004bc50d
// FUNCTION: STARFLEETOP 0x004bc51e
fn_004bc233_Matrix g_0091a188;

// HYPOTHESIS: a global at 0x0091a0d0; its name is not known.
// FUNCTION: STARFLEETOP 0x004bc550
// FUNCTION: STARFLEETOP 0x004bc544
// FUNCTION: STARFLEETOP 0x004bc53a
fn_004bcf06_owner g_0091a0d0;

namespace tState_Namespace_Tactical
{
// MATCH-ONLY: the rectangle test as an inline function; the original reads left and top again
// for the subtraction after it.
static inline bool fn_inline_inRect(const fn_004b7f9e_Rect *rect, int x, int y)
{
	return rect->left <= x && rect->top <= y && rect->right > x && rect->bottom > y;
}

// Turns a screen point inside the view's rectangle into a point on the map (z is 0).
// HYPOTHESIS: the last argument is a tPoint3; slot 4 of the camera manager returns the address
// of its matrix.
// FUNCTION: STARFLEETOP 0x004bc55a
bool tState_Tactical::fn_004bc55a(long x, long y, char *out)
{
	if (!fn_inline_inRect((fn_004b7f9e_Rect *)field_1f0, x, y))
		return false;
	int sx = x - field_1f0[0];
	int sy = y - field_1f0[1];
	tPoint3 target;
	if (!((tCameraMgr *)gObject_00918888)->vfunction7(&target))
		return false;
	fn_004b2cd3_View *view = (fn_004b2cd3_View *)field_200;
	view->fn_004b2d5c(&target, (tMatrix *)((tCameraMgr *)gObject_00918888)->vfunction5());
	tPoint2 point;
	if (!view->fn_004b2eb9(sx, sy, &point))
		return false;
	tPoint3 *result = (tPoint3 *)out;
	result->x = point.x;
	result->y = point.y;
	result->z = 0.0f;
	return true;
}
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

namespace tState_Namespace_Tactical
{
// Acts on the entity whose ID one of the two rectangles carries: while 0x0046a75b(0x20) holds it
// opens the entity's options, otherwise it makes the entity the target of the player's ship.
// HYPOTHESIS: the argument, which is not read, is an int, as 0x004bc5fc's.
// FUNCTION: STARFLEETOP 0x004bc67e
void tState_Tactical::fn_004bc67e(int param_1)
{
	tEntity *ship = g_008e1060.fn_004249c0(g_008e1060.mGetPlayersControledEntity());
	int *area = fn_004ad89d();
	if (!area)
		area = fn_004ad878();
	if (area)
	{
		tEntity *entity = g_008e1060.mFindID(area[6]);
		if (entity && (entity->fProperties & 2))
		{
			if (fn_0046a75b(0x20))
			{
				((fn_00496330_object *)field_248)->fn_00496462((fn_00496253_record *)entity);
				fn_004d31b2((long)"entityopts", 0);
			}
			else if (ship && ship != entity)
				((tObject_0042496f *)ship)->fn_004168ff(entity->fID);
		}
	}
}
}

// Beams a mine to the point of the map under the event's position, when it is within 50 of the
// player's ship and the ship has mines left.
// HYPOTHESIS: supply has no value when the ship has no weapons officer; the original then reads
// through the stack slot it shares with transporter.
// FUNCTION: STARFLEETOP 0x004bc712
void tState_Tactical::fn_004bc712(long *event)
{
	tPoint3 point;
	if (fn_004bc55a(event[6], event[7], (char *)&point))
	{
		tEntityShip *ship = (tEntityShip *)g_008e1060.mGetPlayersControledEntity();
		if (ship && !g_00967af4->vfunction4())
		{
			tTransporterSystem *transporter =
				(tTransporterSystem *)((tShipSystems *)ship->field_ad4)->vfunction88();
			tWeaponsOfficerSystem *weapons = ship->field_ad4->vfunction78();
			tValue<long> *supply;
			if (weapons)
				supply = &weapons->field_d8;
			if (supply->m18 && g_008e1060.mGetDistanceFromEntityToPoint(ship, point) <= 50.0
				&& transporter->dc_HasReadyTransporter())
				transporter->fn_00457026(point);
		}
	}
}

// FUNCTION: STARFLEETOP 0x004bc7d7
void tState_Tactical::fn_004bc7d7(c_0046aa10_message *msg)
{
	if (msg->id == 0x10126)
		g_0091a0d0.fn_004bcf06(msg->m_04);
	else if (msg->id == 0x10127)
		g_0091a0d0.fn_004bcf15(msg->m_04);
	else if (msg->id == 0x10128)
		g_0091a0d0.fn_004bcf32(msg->m_04);
	else if (msg->id == 0x10129)
	{
		g_0091a0d0.fn_004bcf32(0);
		g_0091a0d0.fn_004bcf15(0);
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
