//	tShadowTarget.cpp: tShadowTarget (RTTI); original file unknown.

#include "unsorted/tShadowBase.h"
#include "unsorted/tEntity.h"

extern char g_00917e74;

// HYPOTHESIS: an unclaimed function of the unit at 0x004a6cd1; takes the player's ship.
long fn_004a6cd1( void *aShip );

// FUNCTION: STARFLEETOP 0x004a9695
void tShadowTarget::vfunction8()
{
	tShadowBase::vfunction8();
	fn_00482c00( &mfe8, "ShipRace" );
	fn_00482c00( &m1004, "CaptureData" );
}

// FUNCTION: STARFLEETOP 0x004a9afe
void tShadowTarget::vfunction11( long param_1 )
{
	tShadowBase::vfunction29( (long *)param_1, (long)m28 );
}

// FUNCTION: STARFLEETOP 0x004a9c41
void tShadowTarget::vfunction30()
{
	long value;
	if ( g_00917e74 == 1 )
		value = 0;
	else
	{
		value = fn_004a6cd1( m28 );
		if ( ((tObject_0042496f *)m2c)->field_0xad4->vfunction85() )
		{
			if ( value < 0 )
				value = 0;
			else if ( value > 0xd )
				value = 0xd;
		}
	}
	long old = mfd4;
	mfd8 = old;
	if ( value == old )
		mfe0 = 0;
	else
	{
		mfd4 = value;
		mfe0 = ( value > old ) ? 1 : -1;
		mfdc = 0;
	}
	if ( mfd4 < 9 && m28 )
	{
		tValue<float> *stat = (tValue<float> *)((tObject_0042496f *)m28)->field_0xad4->vfunction35();
		mf9c.vfunction3( stat->m18 );
	}
	else
		mf9c.vfunction3( 0.0f );
}

// FUNCTION: STARFLEETOP 0x004a9d04
long tShadowTarget::vfunction5()
{
	long result = -2;
	if ( m5c < 0x18 )
	{
		tObject_0042496f *ship = (tObject_0042496f *)m28;
		if ( ship )
			result = ship->field_0x86c;
	}
	return result;
}

// HYPOTHESIS: the body is not the original's structure (16.22%): param_2 is unused and the switch over mfd4 is written plainly, while the original shares one call tail under an ebp frame.
// FUNCTION: STARFLEETOP 0x004a9e05
void tShadowTarget::vfunction28( long param_1, char param_2 )
{
	switch ( mfd4 )
	{
	case 0:
	case 1:
		tShadowBase::vfunction28( param_1, 0 );
		break;
	case 2:
	case 3:
	case 4:
		if ( mfe0 < 0 )
			m60[param_1].fn_004cf5ac( mfd4 );
		tShadowBase::vfunction28( param_1, 1 );
		break;
	case 5:
	case 6:
	case 7:
		if ( mfe0 < 0 )
		{
			m60[param_1].fn_004cf42a( 0 );
			m60[param_1].fn_004cf5ac( mfd4 );
		}
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004a9e80
void tShadowTarget::vfunction25()
{
	if ( mfd4 <= 6 )
		tShadowBase::vfunction25();
}

// FUNCTION: STARFLEETOP 0x004a9e8f
void tShadowTarget::vfunction23()
{
	if ( mfd4 <= 6 )
		tShadowBase::vfunction23();
}

// FUNCTION: STARFLEETOP 0x004a9e9e
void tShadowTarget::vfunction21()
{
	if ( mfd4 <= 6 )
		tShadowBase::vfunction21();
}

// FUNCTION: STARFLEETOP 0x004a9ead
void tShadowTarget::vfunction27()
{
	if ( mfd4 <= 6 )
		tShadowBase::vfunction27();
}

// FUNCTION: STARFLEETOP 0x004a9ebc
void tShadowTarget::vfunction26()
{
	if ( mfd4 <= 6 )
		tShadowBase::vfunction26();
}
