// t2DMapControl: a button showing a map.
// Evidence:  class (RTTI: t2DMapControl is a tButton, a tControl; size 0x548; original file unknown)

#include "Tiger/tstring.h"
#include "unsorted/tControl.h"
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tSurface.h"








extern int g_00916f74;	// HYPOTHESIS: the type; the destructor clears it

// HYPOTHESIS: the base is written as tControl because tButton (tValueBtn.h) does not yet derive
// from it. Only the members the functions written so far need are declared.
class t2DMapControl : public tControl
{
public:
	virtual ~t2DMapControl();
	virtual void vfunction8( const tRect *area );
	virtual void vfunction42();

	// HYPOTHESIS: tButton's string; it moves to tButton once that derives from tControl.
	tString field_e4;
	unsigned char field_10c[ 0x114 - 0x10c ];	// tButton's part ends at +0x110
	// 0x004c1919 destroys it: a tSpriteCntl.
	tSpriteCntl field_114;
	unsigned char field_14c[ 0x160 - 0x14c ];
	// HYPOTHESIS: the override of slot 8 draws 80 markers: an image, a position, a value that is -1
	// for none and the index of an overlay image (negative for none). The last array ends at 0x684,
	// past the size of 0x548 given above; one of the two is wrong.
	c_tScrollBar_FieldA8 *field_160[ 0x50 ];
	c_tScrollBar_FieldA8 *field_2a0[ 9 ];
	int field_2c4[ 0x50 ];
	tPoint field_404[ 0x50 ];
	int field_544[ 0x50 ];
};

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
