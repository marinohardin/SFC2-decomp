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

// FUNCTION: STARFLEETOP 0x004a7639
void tShadowBase::vfunction20( char param_1 )
{
	if ( param_1 != mfd2 )
	{
		mfd2 = param_1;
		int i;
		if ( param_1 )
		{
			for ( i = 0; i < 25; i++ )
			{
				if ( mc18[i] )
				{
					int kind = mc18[i]->vfunction13();
					if ( kind < 0x1f || kind > 0x29 )
						m60[i].fn_004cf55c( mc18[i]->vfunction129() );
				}
			}
		}
		else
		{
			for ( i = 0; i < 25; i++ )
			{
				if ( mc18[i] )
					m60[i].fn_004cf55c( 0 );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a7a89
void tShadowPlayer::vfunction11( long param_1 )
{
	tShadowBase::vfunction29( (long *)param_1, (long)gObject_008e1060.fn_00424946() );
}

// FUNCTION: STARFLEETOP 0x004a7c23
void tShadowBase::vfunction6( long param_1 )
{
	m28 = (void *)param_1;
	m2c = (long)gObject_008e1060.fn_00424946();
	if ( m28 )
		m5c = ((tObject_0042496f *)m28)->field_0x870;
	else
		m5c = -1;
	fn_004a72a0();
}

// FUNCTION: STARFLEETOP 0x004a7c5b
void tShadowBase::vfunction12()
{
	if ( m28 )
	{
		int i;
		for ( i = 0; i < 25; i++ )
		{
			if ( mc18[i] )
			{
				vfunction28( i, 0 );
				if ( mfd1 )
					mc18[i]->vfunction63();
			}
		}
		if ( mfd1 )
			mfd1 = 0;
		vfunction24();
		vfunction21();
		vfunction22();
		vfunction23();
		vfunction25();
		vfunction26();
		vfunction27();
	}
}

// FUNCTION: STARFLEETOP 0x004a7cde
void tShadowBase::vfunction22()
{
	tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
	if ( ship && ship->field_0xad4 )
	{
		mf9c.vfunction4( ship->field_0xad4->vfunction121() );
		mf9c.vfunction3( ship->field_0xad4->vfunction122() );
	}
	else
	{
		mf9c.vfunction4( 1.0f );
		mf9c.vfunction3( 0.0f );
	}
}

// FUNCTION: STARFLEETOP 0x004a808c
void tShadowBase::vfunction25()
{
	if ( mfcc )
	{
		float ratio = (float)mfcc->vfunction56() / (float)mfcc->vfunction58();
		long state;
		if ( mfcc->vfunction97() || mfcc->vfunction96() )
			state = 2;
		else if ( ratio > 0.2 )
			state = 0;
		else
			state = 1;
		mefc[3].fn_004cf315( state );
		mefc[3].fn_004cf32d( ratio );
	}
}

// FUNCTION: STARFLEETOP 0x004a812b
void tShadowBase::vfunction23()
{
	if ( mfc0 )
	{
		fn_004a808c_Object *first = mfc0->m80;
		fn_004a808c_Object *second = mfc0->m84;
		if ( first && second )
		{
			float ratio = (float)first->vfunction56() / (float)first->vfunction58();
			ratio = ( (float)second->vfunction56() / (float)second->vfunction58() + ratio ) * 0.5f;
			long state;
			if ( first->vfunction97() || first->vfunction96() || second->vfunction97() || second->vfunction96() )
				state = 2;
			else if ( ratio > 0.2 )
				state = 0;
			else
				state = 1;
			mefc[0].fn_004cf315( state );
			mefc[0].fn_004cf32d( ratio );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a822d
void tShadowBase::vfunction27()
{
	if ( mfc4 )
	{
		float ratio = (float)mfc4->vfunction56() / (float)mfc4->vfunction58();
		long state;
		if ( mfc4->vfunction97() || mfc4->vfunction96() )
			state = 2;
		else if ( ratio > 0.2 )
			state = 0;
		else
			state = 1;
		mefc[1].fn_004cf315( state );
		mefc[1].fn_004cf32d( ratio );
	}
}

// FUNCTION: STARFLEETOP 0x004a82cc
void tShadowBase::vfunction26()
{
	if ( mfc8 )
	{
		float ratio = (float)mfc8->vfunction56() / (float)mfc8->vfunction58();
		long state;
		if ( mfc8->vfunction97() || mfc8->vfunction96() )
			state = 2;
		else if ( ratio > 0.2 )
			state = 0;
		else
			state = 1;
		mefc[2].fn_004cf315( state );
		mefc[2].fn_004cf32d( ratio );
	}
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
