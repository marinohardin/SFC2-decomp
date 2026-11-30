//	tShadowBase.cpp: tShadowShip and tShadowBase (RTTI); original file unknown.

#include "unsorted/tShadowBase.h"
#include "unsorted/tEntity.h"

extern long g_00917e78;

// FUNCTION: STARFLEETOP 0x004a703d
tShadowBase::tShadowBase()
{
	m28 = 0;
	m2c = 0;
	m5c = -1;
	mfd1 = 0;
	fn_004a72a0();
}

// FUNCTION: STARFLEETOP 0x004a7198
long tShadowBase::vfunction4()
{
	return m5c;
}

// FUNCTION: STARFLEETOP 0x004a72a0
void tShadowBase::fn_004a72a0()
{
	tWeaponStat stat;
	stat.m0c = -1;
	stat.m28 = -1;
	m30 = 0;
	m34 = 0;
	m38 = 0;
	m40 = 0;
	stat.m2c = 0.0f;

	int i;
	for ( i = 0; i < 25; i++ )
	{
		m60[i].vfunction2( stat );
		mc18[i] = 0;
	}

	for ( i = 0; i < 6; i++ )
	{
		mc7c[i] = -1;
		md24[i] = -1;
		mdcc[i] = -1;
		me74[i] = 0;
		m44[i] = 0;
	}

	me8c[0] = -1;
	me8c[1] = -1;
	me8c[2] = -1;
	mee0 = -1;

	for ( i = 0; i < 4; i++ )
	{
		mefc[i].fn_004cf315( -1 );
		mefc[i].fn_004cf5ac( 0 );
		mefc[i].fn_004cf594( -1 );
	}

	tMinMaxFloat *value = &mf9c;
	mfc0 = 0;
	mfc4 = 0;
	mfc8 = 0;
	mfcc = 0;
	value->vfunction3( 0.0f );
	mfd2 = 0;
}

// FUNCTION: STARFLEETOP 0x004a742f
void tShadowBase::fn_00401038( long param_1 )
{
	m28 = 0;
	m2c = 0;
}

// FUNCTION: STARFLEETOP 0x004a7a89
void tShadowPlayer::vfunction11( long param_1 )
{
	tShadowBase::vfunction29( (long *)param_1, (long)gObject_008e1060.fn_00424946() );
}

// FUNCTION: STARFLEETOP 0x004a846b
tShadowPlayer::tShadowPlayer() : mfd8( -1 ), mfdc( 0 )
{
	mfd0 = 1;
	mfd1 = 1;
	mfd4 = 0x19;
	g_00917e78 = 0;
	mfe0 = -1;
	mfe4 = 1;
}

// FUNCTION: STARFLEETOP 0x004a84b8
// FUNCTION: STARFLEETOP 0x004a84d4
tShadowPlayer::~tShadowPlayer()
{
}

// FUNCTION: STARFLEETOP 0x004a84df
void tShadowPlayer::vfunction13()
{
	if ( m30 )
		m30->vfunction42();
}

// FUNCTION: STARFLEETOP 0x004a84ef
void tShadowPlayer::vfunction14()
{
	tEntity *entity = gObject_008e1060.fn_00424946();
	while ( mfd0 && entity )
		fn_004a851c();
}

// FUNCTION: STARFLEETOP 0x004a936d
long tShadowPlayer::vfunction5()
{
	tEntity *entity = gObject_008e1060.fn_00424946();
	if ( !entity )
		return -2;
	return ((tObject_0042496f *)entity)->field_0x86c;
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
