//	tShadowPlayer.cpp: tShadowPlayer (RTTI); original file unknown.

#include "unsorted/tShadowBase.h"
#include "unsorted/tEntity.h"

extern long g_00917e78;
extern long g_0092df04;
extern long g_0092df08;

// HYPOTHESIS: two unclaimed functions of the unit at 0x0048f0d6; the second takes a weapon.
void fn_0048f0d6();
void fn_0048f689( fn_004a7639_Object *aObject );
// HYPOTHESIS: an unclaimed function of the unit at 0x004ca9ff.
void fn_004ca9ff( int param_1 );
// HYPOTHESIS: an unclaimed function of the unit at 0x004d33a8 (a code and a value).
void fn_004d33a8( long param_1, long param_2 );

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

// FUNCTION: STARFLEETOP 0x004a884c
void tShadowPlayer::vfunction28( long param_1, char param_2 )
{
	tShadowBase::vfunction28( param_1, param_2 );
	if ( m60[param_1].m18.m08 && m60[param_1].m18.m09 && m60[param_1].m18.m0c == 0 )
	{
		if ( !mc18[param_1]->vfunction133() )
			fn_004ca9ff( 1 );
	}
	if ( mfe0 < 2 )
	{
		fn_004a7639_Object **weapon = &mc18[param_1];
		if ( (*weapon)->vfunction64() )
		{
			long kind = (*weapon)->mf8;
			if ( kind >= 8 && kind <= 0xe )
				mfe0 = 1;
			else
				mfe0 = 2;
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a88ea
void tShadowPlayer::vfunction15( long param_1 )
{
	tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
	if ( ship )
	{
		fn_004a7639_Object **weapons = (fn_004a7639_Object **)ship->field_0xa54[param_1];
		if ( weapons )
		{
			long kind = -1;
			int first;
			ship->field_0xad4->vfunction18( 0 );
			for ( int i = 0; i < 25; i++ )
			{
				if ( weapons[i] )
				{
					weapons[i]->m136 = 1;
					if ( kind == -1 )
					{
						kind = weapons[i]->vfunction13();
						first = i;
					}
					else
						kind = 0x6a;
				}
			}
			if ( m30 )
				m30->vfunction42();
			if ( kind == 0x6a )
				fn_0048f0d6();
			else if ( kind == -1 )
				fn_0048f689( 0 );
			else
				fn_0048f689( weapons[first] );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a8992
void tShadowPlayer::vfunction16( long param_1 )
{
	tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
	if ( ship )
	{
		void **weapons = ship->field_0xa54[param_1];
		int i;
		if ( weapons )
		{
			for ( i = 0; i < 25; i++ )
			{
				if ( weapons[i] )
					m60[i].fn_004cf574( param_1, 0 );
			}
			delete weapons;
		}
		ship->fn_00414b47( param_1 );
		weapons = ship->field_0xa54[param_1];
		if ( weapons )
		{
			for ( i = 0; i < 25; i++ )
			{
				if ( mc18[i] && mc18[i]->m136 )
				{
					weapons[i] = mc18[i];
					m60[i].fn_004cf574( param_1, 1 );
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a8a54
void tShadowPlayer::vfunction17( long param_1, long param_2 )
{
	tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
	if ( ship )
	{
		if ( mc18[param_2] )
		{
			void **weapons = ship->field_0xa54[param_1];
			if ( !weapons )
			{
				ship->fn_00414b47( param_1 );
				weapons = ship->field_0xa54[param_1];
			}
			weapons[param_2] = mc18[param_2];
			m60[param_2].fn_004cf574( param_1, 1 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a8ac1
void tShadowPlayer::vfunction18( long param_1, long param_2 )
{
	tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
	if ( ship )
	{
		void **weapons = ship->field_0xa54[param_1];
		if ( weapons && mc18[param_2] )
		{
			weapons[param_2] = 0;
			m60[param_2].fn_004cf574( param_1, 0 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a92a1
void tShadowPlayer::vfunction12()
{
	mfe0 = 0;
	fn_004ca9ff( 0 );
	tEntity *entity = gObject_008e1060.fn_00424946();
	void *ship = m28;
	if ( ship != entity )
	{
		mfe0 = -1;
		mfe4 = 1;
		vfunction6( (long)entity );
		if ( entity && ship )
			fn_0048f0d6();
		if ( entity )
			fn_004a8b06();
	}
	else
	{
		if ( mfd0 )
		{
			for ( int i = 0; i < 25; i++ )
			{
				if ( mc18[i] )
					mc18[i]->vfunction63();
			}
			fn_004a851c();
		}
		tShadowBase::vfunction12();
	}
	if ( mfe4 && mfe0 > -1 )
	{
		mfe4 = 0;
		fn_004d33a8( 0x1009b, mfe0 );
	}
	g_0092df04 = m34;
	g_0092df08 = (long)m30;
}

// FUNCTION: STARFLEETOP 0x004a936d
long tShadowPlayer::vfunction5()
{
	tEntity *entity = gObject_008e1060.fn_00424946();
	if ( !entity )
		return -2;
	return ((tObject_0042496f *)entity)->field_0x86c;
}

// FUNCTION: STARFLEETOP 0x004a9386
void tShadowPlayer::vfunction24()
{
	tEntity *ship = gObject_008e1060.fn_00424946();
	if ( ship )
	{
		tShadowBase::vfunction24();
		for ( int i = 0; i < 6; i++ )
		{
			if ( mfe0 != 0 )
				break;
			if ( me74[i] && me74[i]->vfunction109() )
				mfe0 = 1;
		}
		fn_004a836b( gObject_008e1060.fn_lookup( ship->vfunction12() ) );
	}
}
