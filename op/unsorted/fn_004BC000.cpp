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

extern tEntityMgr g_008e1060;
extern fn_004bcf06_owner g_0091a0d0;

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

extern "C" double fn_00737fa4( double );	// HYPOTHESIS: the C library's cos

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
		field_04[i].x = sin( angle ) * range * radius;
		field_04[i].y = fn_00737fa4( angle ) * range * radius;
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
extern tMatrix gMatrix_0091a088;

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
