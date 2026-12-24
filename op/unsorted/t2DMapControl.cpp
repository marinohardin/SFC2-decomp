// t2DMapControl: a button showing a map.
// Evidence:  class (RTTI: t2DMapControl is a tButton, a tControl; size 0x548; original file unknown)
#define fn_t2DMapControl_cpp 1	// MATCH-ONLY: tValueBtn.h declares tButton's 0x00686220 for this unit
#include "Tiger/tstring.h"
#include "unsorted/tValueBtn.h"	// tButton
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tSurface.h"
#include "unsorted/tAIHelmOfficer.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tListBox_Base.h"	// HYPOTHESIS: g_00c69100 is declared there for now
#include "unsorted/tUIStage.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tNetMsg_kMoveTo.h"
#include "unsorted/tNetMsg_kMoveInDirection.h"

char fn_0046a9f3();
short ArcTangent( float x, float y );

extern tUIStage g_0092e4a0;
extern tEntityMgr g_008e1060;
extern int g_00916f74;	// HYPOTHESIS: the type; the constructor stores the control, the destructor clears it

// MATCH-ONLY: the destructor expands tButton's (0x004c1847), which unsorted/tButton.cpp defines.
inline tButton::~tButton()
{
}

#include "unsorted/t2DMapControl.h"
#include "unsorted/tButtonAsset.h"































// FUNCTION: STARFLEETOP 0x004ce5c3
t2DMapControl::t2DMapControl()
{
	g_00916f74 = (int) this;

	int i;
	for ( i = 0; i < 0x50; i++ )
	{
		field_160[ i ] = 0;
		field_2c4[ i ] = -1;
		field_544[ i ] = -1;
	}
	for ( i = 0; i < 9; i++ )
		field_2a0[ i ] = 0;
	for ( i = 0; i < 4; i++ )
		field_2c4[ i ] = 0;

	int id = (int) g_0092e4a0.fn_004d4687( (long) "Map2DBorders" );
	if ( id )
	{
		c_00677060_Result *found = g_00c69100.fn_00677060( id );
		if ( found )
		{
			field_160[ 0 ] = g_00c69100.fn_00677380( found->field_128[ 0 ] );
			field_160[ 1 ] = g_00c69100.fn_00677380( found->field_128[ 1 ] );
			field_160[ 2 ] = field_160[ 0 ];
			field_160[ 3 ] = field_160[ 1 ];
		}
	}

	field_154 = 0.0f;
	field_158 = 0.0f;
	field_70 = 1;
	fn_004ceb50( 2 );
}

// FUNCTION: STARFLEETOP 0x004ce6bf
void t2DMapControl::vfunction42()
{
	tControl::vfunction42();

	field_114.fn_00685fc0( this );
}

// FUNCTION: STARFLEETOP 0x004ce6d5
// FUNCTION: STARFLEETOP 0x004ce6f1
t2DMapControl::~t2DMapControl()
{
	g_00916f74 = 0;
}

// FUNCTION: STARFLEETOP 0x004ce74e
void t2DMapControl::vfunction8( const tRect *area )
{
	tControl::vfunction8( area );

	tRect rect( field_34 );
	rect.mClip( area );

	for ( int i = 0; i < 0x50; i++ )
	{
		if ( field_404[ i ].x > 0 && field_160[ i ] && field_2c4[ i ] != -1 )
		{
			field_14->fn_00675280( field_160[ i ], field_404[ i ].x, field_404[ i ].y, &rect, 0, 1 );
			if ( field_544[ i ] >= 0 )
				field_14->fn_00675280( field_2a0[ field_544[ i ] ], field_404[ i ].x, field_404[ i ].y, &rect, 0, 1 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004ce80a
void t2DMapControl::vfunction37( tAsset *asset )
{
	fn_00686220( asset );

	tValueBtnAsset *button = dynamic_cast< tValueBtnAsset * >( asset );
	if ( button )
	{
		field_110 = button->field_118;
		field_114.fn_004c99f4( &button->field_11C );
		field_114.fn_006860f0( this );
		field_114.fn_00685fc0( this );
	}
}

// FUNCTION: STARFLEETOP 0x004ce86b
bool t2DMapControl::vfunction31( c_tListBox_Base_Event *event )
{
	if ( !vfunction14() && ( field_40 & 1 ) )
	{
		tPoint pt( event->field_04, event->field_08 );
		if ( event->field_00 == 6 )
		{
			for ( int i = 0x4f; i >= 4; i-- )
			{
				if ( field_404[ i ].x > 0 && field_160[ i ] && field_2c4[ i ] > 0
					&& field_404[ i ].x - 1 <= pt.x && field_404[ i ].x + 1 >= pt.x
					&& field_404[ i ].y - 1 <= pt.y && field_404[ i ].y + 1 >= pt.y )
				{
					// MATCH-ONLY: the cast to tObject_00525081; tEntityMgr has no declaration of 0x00525081.
					int id = ( (tObject_00525081 *)&g_008e1060 )->fn_00525081();
					if ( id != field_2c4[ i ] )
					{
						tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.fn_0042496f( id );
						ship->fn_004168ff( field_2c4[ i ] );
						break;
					}
				}
			}
		}
		return tControl::vfunction31( event );
	}
	return false;
}

// Orders the player's ship to the point clicked, or to turn towards it.
// FUNCTION: STARFLEETOP 0x004ce947
void t2DMapControl::vfunction43( tPoint pt )
{
	field_74.fn_0067f090( (tVisGroup *)this, 2, 0 );
	if ( fn_0046a9f3() )
	{
		tPoint3 pos;
		if ( fn_004cea3a( &pt, &pos ) )
		{
			int id = ( (tObject_00525081 *)&g_008e1060 )->fn_00525081();
			tNetMsg_kMoveTo msg;
			msg.field_4 = pos;
			( (tEntityShip *)g_008e1060.fn_0042496f( id ) )->fn_00414cad( &msg );
		}
	}
	else
	{
		tPoint3 pos;
		if ( fn_004cea3a( &pt, &pos ) )
		{
			int id = ( (tObject_00525081 *)&g_008e1060 )->fn_00525081();
			tPoint3 toPoint = pos - g_008e1060.mGetPlayersControledEntity()->fCurrPos;
			toPoint.mNormalize();
			tNetMsg_kMoveInDirection msg( ArcTangent( toPoint.x, toPoint.y ) & 0x1fff, 0 );
			( (tEntityShip *)g_008e1060.fn_0042496f( id ) )->fn_00414bfa( &msg );
		}
	}
}
