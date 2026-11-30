//	tShadowTarget.cpp: tShadowTarget (RTTI); original file unknown.

#include "unsorted/tShadowBase.h"
#include "unsorted/tEntity.h"

extern char g_00917e74;

// HYPOTHESIS: an unclaimed function of the unit at 0x004a6cd1; takes the player's ship.
long fn_004a6cd1( void *aShip );

// MATCH-ONLY: tShadowTarget's constructor (STARFLEETOP 0x004a943b) has the constructors of
// tValueBase and tNotifier expanded inline, which unsorted/tValueBase.h declares out of line.
// Defined inline here, VC6 expands tNotifier's for all three tValue<long> members, where the
// original calls it out of line (0x004365cd) for the third (m1044).
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

// FUNCTION: STARFLEETOP 0x004a943b
tShadowTarget::tShadowTarget()
{
	mfd0 = 0;
	mfdc = 0;
	mfd4 = 0xd;
	mfd8 = 0xd;
	mf9c.vfunction4( 1.0f );
	mf9c.vfunction3( 0.0f );
	mfe8 = 0;
	m1004.fn_004cf594( 0x1a );
	m1004.fn_004cf5ac( 0x1a );
	m1004.fn_004cf5c4( 0.0f );
	m3c = -1;
	m1060.fn_004a68e2( &m1028 );
	m1060.vfunction3( "EnemyMarines" );
	m10b0.fn_004a68e2( &m1044 );
	m10b0.vfunction3( "FriendlyMarines" );
}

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

// The original tests mfd4 against 1, 4, 6 and 7 in turn (no switch) and leaves param_2 unused.
// Its two last tests are two branches with the same body: written as one, VC6 merges them but
// drops the original's ebp frame.
// FUNCTION: STARFLEETOP 0x004a9e05
void tShadowTarget::vfunction28( long param_1, char param_2 )
{
	long state = mfd4;
	if ( state <= 1 )
		tShadowBase::vfunction28( param_1, 0 );
	else if ( state <= 4 )
	{
		if ( mfe0 < 0 )
			m60[param_1].fn_004cf5ac( state );
		tShadowBase::vfunction28( param_1, 1 );
	}
	else if ( state <= 6 )
	{
		if ( mfe0 < 0 )
		{
			m60[param_1].fn_004cf42a( 0 );
			m60[param_1].fn_004cf5ac( mfd4 );
		}
	}
	else if ( state <= 7 )
	{
		if ( mfe0 < 0 )
		{
			m60[param_1].fn_004cf42a( 0 );
			m60[param_1].fn_004cf5ac( mfd4 );
		}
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
