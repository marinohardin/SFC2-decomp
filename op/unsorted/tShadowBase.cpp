//	tShadowBase.cpp: shadow-class construction and tShadowBase/tShadowPlayer methods; original file unknown.

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tShadowBase.h"
#include "unsorted/tEntityMgr.h"
#include "Tiger/tstring.h"
#include "Tiger/tFormatStr.h"
#include "Tiger/tstringtag.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tBaseWeapon.h"
#include <stdio.h>
#include <string.h>

extern tEntityMgr g_008e1060;

tAngle ArcTangent( float x, float y );
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );
// HYPOTHESIS: a table of the original's names: "Shield1" to "Shield6" come first.
extern const char *g_0084fe30[18];
// HYPOTHESIS: tables of the original's: the 25 names "Weapon1"..., the name of each kind of
// weapon and the four names "Sensors"...
extern const char *g_0084fdcc[25];
extern const char *g_00850040[];
extern const char *g_0084fe78[4];

// HYPOTHESIS: a global tMatrix at 0x00917e30; its name is not known.
// FUNCTION: STARFLEETOP 0x004a6f1a
// FUNCTION: STARFLEETOP 0x004a6f2b
tMatrix g_00917e30;

// The original leaves the ship unset when the weapon has no owner: it reads the variable's stack
// slot, which VC6 shares with the parameter.
// HYPOTHESIS: the object is a tBaseWeapon; the slots called here fit that class's.
// FUNCTION: STARFLEETOP 0x004a6f3d
int fn_004a6f3d( void *aObject )
{
	tBaseWeapon *weapon = (tBaseWeapon *)aObject;
	vfunction33_result *ship;
	if ( weapon && weapon->vfunction43() )
		ship = weapon->vfunction43()->vfunction108();
	char local = 0;
	if ( ship )
		local = g_008e1060.fn_004235fa( ship->field_1c );
	if ( weapon->vfunction97() || ( local && weapon->vfunction96() ) )
		return 2;
	if ( weapon->vfunction134() )
		return 0;
	return weapon->vfunction106() > 0 ? 3 : 1;
}

// FUNCTION: STARFLEETOP 0x004a6fd8
tShadowShip *fn_004a6fd8( long param_1 )
{
	if ( param_1 == 0 )
		return new tShadowPlayer;
	if ( param_1 == 1 )
		return new tShadowTarget;
	return 0;
}

// FUNCTION: STARFLEETOP 0x004a703d
tShadowBase::tShadowBase()
{
	m28 = 0;
	m2c = 0;
	m5c = -1;
	mfd1 = 0;
	fn_004a72a0();
}

// The implicit constructor's out-of-line copy, made for mefc.
// HYPOTHESIS: the same stores in another order: the original writes the vftable right after fld1,
// before the word at +0x1c and the float; the rebuild writes it last.
// FUNCTION: STARFLEETOP 0x004a7151 ??0tValueIntStat@@QAE@XZ

// FUNCTION: STARFLEETOP 0x004a7177 ??_GtShadowShip@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004a7198
long tShadowBase::vfunction4()
{
	return m5c;
}

// FUNCTION: STARFLEETOP 0x004a71a7 ??_GtShadowBase@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004a71c3 ??1tShadowBase@@UAE@XZ

// FUNCTION: STARFLEETOP 0x004a72a0
void tShadowBase::fn_004a72a0()
{
	tWeaponStat stat;
	stat.m0c = -1;
	m30 = 0;
	stat.m28 = -1;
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

// FUNCTION: STARFLEETOP 0x004a743a
void tShadowBase::vfunction8()
{
	fn_00482c00( &mf9c, "PhaserPower" );
	for ( int i = 0; i < 25; i++ )
		fn_00482c00( &m60[i], g_0084fdcc[i] );
	fn_00482c00( &mc7c[0], "Shield1" );
	fn_00482c00( &mc7c[1], "Shield2" );
	fn_00482c00( &mc7c[2], "Shield3" );
	fn_00482c00( &mc7c[3], "Shield4" );
	fn_00482c00( &mc7c[4], "Shield5" );
	fn_00482c00( &mc7c[5], "Shield6" );
	fn_00482c00( &md24[0], "Reinf1" );
	fn_00482c00( &md24[1], "Reinf2" );
	fn_00482c00( &md24[2], "Reinf3" );
	fn_00482c00( &md24[3], "Reinf4" );
	fn_00482c00( &md24[4], "Reinf5" );
	fn_00482c00( &md24[5], "Reinf6" );
	fn_00482c00( &mdcc[0], "ShieldPowerR" );
	fn_00482c00( &mdcc[1], "ShieldPowerBR" );
	fn_00482c00( &mdcc[2], "ShieldPowerBL" );
	fn_00482c00( &mdcc[3], "ShieldPowerL" );
	fn_00482c00( &mdcc[4], "ShieldPowerTL" );
	fn_00482c00( &mdcc[5], "ShieldPowerTR" );
	fn_00482c00( &me8c[0], "Engine1" );
	fn_00482c00( &me8c[1], "Engine2" );
	fn_00482c00( &me8c[2], "Engine3" );
	fn_00482c00( &mee0, "Cloak" );
	for ( int j = 0; j < 4; j++ )
		fn_00482c00( &mefc[j], g_0084fe78[j] );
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

// FUNCTION: STARFLEETOP 0x004a76ab
void tShadowPlayer::vfunction9( long param_1 )
{
	if ( param_1 )
	{
		m38 = (fn_004a84df_Object *)param_1;
		tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
		if ( ship && ship->field_0xad4 )
		{
			me74[0] = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction101();
			me74[1] = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction102();
			me74[2] = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction103();
			me74[3] = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction104();
			me74[4] = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction105();
			me74[5] = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction106();
			for ( int i = 0; i < 6; i++ )
			{
				fn_004a9386_Object *system = me74[i];
				fn_004a9d1b_Object *object = m38->fn_004bec6b( g_0084fe30[i] );
				if ( object )
				{
					if ( (long)ship != m2c )
					{
						system = 0;
						object->vfunction15( 1 );
					}
					object->vfunction49( mfd0 );
					object->vfunction51( system );
				}
				object = m38->fn_004bec6b( g_0084fe30[i + 6] );
				if ( object )
				{
					if ( (long)ship != m2c )
						object->vfunction15( 1 );
					object->vfunction49( mfd0 );
					object->vfunction51( system );
				}
				object = m38->fn_004bec6b( g_0084fe30[i + 12] );
				m44[i] = object;
				if ( object )
				{
					if ( (long)ship != m2c )
						object->vfunction15( 1 );
					object->vfunction49( 1 );
					object->vfunction51( system );
				}
			}
			vfunction24();
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a7856
void tShadowPlayer::vfunction10( long param_1 )
{
	if ( param_1 )
	{
		m30 = (fn_004a84df_Object *)param_1;
		tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
		if ( ship )
		{
			for ( int i = 0; i < 25; i++ )
			{
				fn_004a9d1b_Object *object = m30->fn_004bec6b( g_0084fdcc[i] );
				if ( object )
				{
					fn_004a7639_Object *weapon = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction148( i + 0x31 );
					if ( weapon )
					{
						long kind = weapon->vfunction13();
						object->vfunction48( g_00850040[kind] );
						((tValueIntStat *)&m60[i])->fn_004cf594( kind );
						m60[i].fn_004cf42a( 0 );
						m60[i].fn_004cf4e0( weapon->vfunction104() + 1 );
						m60[i].fn_004cf494( weapon->m38 );
						m60[i].fn_004cf442( 0, weapon->vfunction79() );
						m60[i].fn_004cf442( 1, weapon->vfunction79() );
						m60[i].fn_004cf442( 2, weapon->vfunction109() );
						m60[i].fn_004cf442( 3, weapon->vfunction110() );
						m60[i].fn_004cf442( 4, weapon->vfunction111() );
						m60[i].fn_004cf544( -1 );
						if ( mfd2 && ( kind < 0x1f || kind > 0x29 ) )
							m60[i].fn_004cf55c( weapon->vfunction129() );
						else
							m60[i].fn_004cf55c( 0 );
						tObject_0042496f *current = (tObject_0042496f *)gObject_008e1060.fn_00424946();
						if ( current )
						{
							for ( int j = 0; j < 10; j++ )
							{
								void **weapons = current->field_0xa54[j];
								if ( weapons && weapons[i] )
									m60[i].fn_004cf574( j, 1 );
								else
									m60[i].fn_004cf574( j, 0 );
							}
							mc18[i] = weapon;
							if ( (long)current != m2c )
							{
								weapon = 0;
								object->vfunction15( 1 );
							}
							else if ( !mfd0 )
								((tValueIntStat *)&m60[i])->fn_004cf5ac( 0 );
							vfunction28( i, 0 );
						}
					}
					else
						object->vfunction48( 0 );
					object->vfunction51( weapon );
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x004a7a89
void tShadowPlayer::vfunction11( long param_1 )
{
	tShadowBase::vfunction29( (long *)param_1, (long)gObject_008e1060.fn_00424946() );
}

// The original keeps the object it fetches in param_1; VC6 puts both parameters in memory then.
// FUNCTION: STARFLEETOP 0x004a7aa6
void tShadowBase::vfunction29( long *param_1, long param_2 )
{
	if ( param_1 && param_2 )
	{
		m34 = (long)param_1;
		for ( int i = 0; i < 4; i++ )
		{
			fn_004a9d1b_Object *object = ((fn_004a84df_Object *)m34)->fn_004bec6b( g_0084fe78[i] );
			if ( object )
			{
				switch ( i )
				{
				case 0:
					param_1 = (long *)( mfc0 = (fn_004a812b_Group *)((fn_004a99eb_Object *)((tObject_0042496f *)param_2)->field_0xad4)->vfunction85() );
					break;
				case 1:
					param_1 = (long *)( mfc4 = (fn_004a808c_Object *)((fn_004a99eb_Object *)((tObject_0042496f *)param_2)->field_0xad4)->vfunction88() );
					break;
				case 2:
					param_1 = (long *)( mfc8 = (fn_004a808c_Object *)((fn_004a99eb_Object *)((tObject_0042496f *)param_2)->field_0xad4)->vfunction76() );
					break;
				case 3:
					param_1 = (long *)( mfcc = (fn_004a808c_Object *)((fn_004a99eb_Object *)((tObject_0042496f *)param_2)->field_0xad4)->vfunction89() );
					break;
				}
				if ( param_1 )
				{
					long kind = ((fn_004a7639_Object *)param_1)->vfunction13();
					mefc[i].fn_004cf594( kind );
					object->vfunction48( g_00850040[kind] );
					mefc[i].fn_004cf315( 0 );
					if ( param_2 != m2c )
					{
						mefc[i].fn_004cf5ac( 0xd );
						param_1 = 0;
						object->vfunction15( 1 );
						object->vfunction49( 1 );
					}
					else
					{
						mefc[i].fn_004cf5ac( 0 );
						object->vfunction49( 0 );
					}
				}
				else
				{
					mefc[i].fn_004cf594( -1 );
					mefc[i].fn_004cf315( -1 );
					object->vfunction48( 0 );
				}
				object->vfunction51( param_1 );
			}
		}
		vfunction12();
	}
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
	tObject_0042496f *ship = (tObject_0042496f *)g_008e1060.mGetPlayersControledEntity();
	if ( ship && ship->field_0xad4 )
	{
		mf9c.vfunction4( ship->field_0xad4->vfunction121() );
		float level = ship->field_0xad4->vfunction122();
		mf9c.vfunction3( level );
	}
	else
	{
		mf9c.vfunction4( 1.0f );
		mf9c.vfunction3( 0.0f );
	}
}

// FUNCTION: STARFLEETOP 0x004a7d59
void tShadowBase::vfunction24()
{
	tEntity *entity = gObject_008e1060.fn_00424946();
	if ( entity )
	{
		for ( int i = 0; i < 6; i++ )
		{
			long state = 4;
			if ( me74[i] )
			{
				float ratio = (float)me74[i]->vfunction56() / (float)me74[i]->vfunction58();
				if ( ratio >= 0.01 && me74[i]->vfunction109() )
				{
					if ( ratio >= 0.9 )
						state = 0;
					else if ( ratio >= 0.45 )
						state = 1;
					else
						state = 2;
					if ( me74[i]->vfunction100() < 0.01 )
						state = 4;
				}
				else
					state = 4;
				float margin = me74[i]->vfunction106();
				if ( margin == 0.0f )
				{
					md24[i] = 4;
					mdcc[i] = ( state != 4 );
				}
				else
				{
					md24[i] = (long)( 3.0f - margin );
					mdcc[i] = 2;
				}
			}
			mc7c[i] = state;
		}
		fn_004a836b( gObject_008e1060.fn_lookup( entity->vfunction12() ) );
	}
}

// FUNCTION: STARFLEETOP 0x004a7ee6
void tShadowBase::vfunction28( long param_1, char param_2 )
{
	char beam;
	long kind = mc18[param_1]->mf8;
	if ( kind >= 8 && kind <= 0xe )
		beam = 1;
	else
	{
		beam = 0;
		if ( param_2 )
			return;
	}
	long state = fn_004a6f3d( mc18[param_1] );
	m60[param_1].fn_004cf442( 0, mc18[param_1]->vfunction79() );
	m60[param_1].fn_004cf442( 1, mc18[param_1]->vfunction79() );
	m60[param_1].fn_004cf442( 2, mc18[param_1]->vfunction109() );
	m60[param_1].fn_004cf442( 3, mc18[param_1]->vfunction110() );
	m60[param_1].fn_004cf442( 4, mc18[param_1]->vfunction111() );
	if ( state == 0 && m60[param_1].m18.m28 > 1 )
	{
		long count = m60[param_1].m18.m28;
		state = 0;
		for ( long j = 1; j <= count; j++ )
		{
			if ( m60[param_1].m18.get_m10( j ) == m60[param_1].m18.get_m24() )
				state++;
		}
		if ( state != count )
			m60[param_1].fn_004cf42a( 3 );
		else
			m60[param_1].fn_004cf42a( 0 );
	}
	else
		m60[param_1].fn_004cf42a( state );
	if ( beam )
		m60[param_1].fn_004cf544( mc18[param_1]->vfunction66() == 0xc );
	else
		m60[param_1].fn_004cf494( mc18[param_1]->m38 );
	m60[param_1].fn_004cf3fa( mc18[param_1]->m136 );
	m60[param_1].fn_004cf4f8( (float)mc18[param_1]->vfunction56() / (float)mc18[param_1]->vfunction58() );
	m60[param_1].fn_004cf412( mc18[param_1]->vfunction132( 0 ) );
}

// MATCH-ONLY: vfunction23, vfunction25, vfunction26 and vfunction27 are near-duplicate bodies, each comparing ratio > 0.2 as a double: that form is what the original's bytes need; do not merge or simplify them.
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

// FUNCTION: STARFLEETOP 0x004a836b
void tShadowBase::fn_004a836b( tEntity *aEntity )
{
	if ( m28 )
	{
		tObject_0042496f *ship = (tObject_0042496f *)m28;
		tPoint3 position = ship->field_0x34;
		short facing = ship->field_0x90;
		tPoint3 target( 0.0f, 0.0f, 0.0f );
		fn_004a9d1b_Object *sector = 0;
		if ( aEntity )
		{
			target = aEntity->fCurrPos;
			tPoint3 direction;
			direction = target - position;
			direction.mNormalize();
			facing -= ArcTangent( direction.x, direction.y ) & kAngleMask;
			facing &= kAngleMask;
			double degrees = facing * ( -360.0 / kAngle360 );
			sector = m44[ ( ( 30 - (int)degrees ) / 60 ) % 6 ];
		}
		if ( sector != m40 )
		{
			if ( m40 )
				m40->vfunction49( 1 );
			if ( sector )
				sector->vfunction49( 0 );
			m40 = sector;
		}
	}
}

// HYPOTHESIS: what the pointer at 0x00968d3c holds, a place the HUD puts text; only the slots
// 0x004a8b06 calls are declared: one clears it, the two others add a line (a narrow or a wide
// string) and take its color by address.
class fn_004a8b06_Object
{
public:
	virtual void vfunction1();
	virtual void vfunction2();
	virtual void vfunction3( const char *param_1, long *param_2 );
	virtual void vfunction4( unsigned short *param_1, long *param_2 );
};

extern fn_004a8b06_Object *g_00968d3c;
// HYPOTHESIS: three colors of the original's (0xffff0000, 0xff00ff00 and 0xffffff00), a flag
// 0x004a8b06 reads as a test and a byte that picks the other language's texts.
extern long g_007a0fc0;
extern long g_007a0fc4;
extern long g_007a0fc8;
extern long g_00918734;
extern char g_00c38458;
void fn_004ab699( unsigned char *aColor );

extern long g_00917e78;
extern long g_0092df04;
extern long g_0092df08;

// HYPOTHESIS: two unclaimed functions of the unit at 0x0048f0d6; the second takes a weapon.
void fn_0048f0d6();
void fn_0048f689( fn_004a7639_Object *aObject );
// HYPOTHESIS: an unclaimed function of the unit at 0x004ca9ff.
void fn_004ca9ff( int param_1 );
// HYPOTHESIS: an unclaimed function of the unit at 0x004d33a8 (a code and a value).
long fn_004d33a8( long param_1, long param_2 );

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

// FUNCTION: STARFLEETOP 0x004a851c
void tShadowPlayer::fn_004a851c()
{
	tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_00424946();
	tStringGroupTag *messages = new tStringGroupTag( "Powerup" );
	fn_004a851c_Object *board = 0;
	if ( ship )
		board = ((fn_004a99eb_Object *)ship->field_0xad4)->vfunction81();
	if ( mfd0 && ship )
	{
		if ( --mfdc <= 0 )
		{
			if ( mfd8 < 0 )
				mfd8++;
			mfdc = 10;
			if ( mfd8 == 6 )
			{
				mfd4--;
				while ( mfd4 >= 0 && !mc18[mfd4] )
					mfd4--;
				if ( mfd4 >= 0 )
				{
					char name[0x50];
					strcpy( name, "PlayerSchem." );
					strcat( name, g_0084fdcc[mfd4] );
					fn_004a9d1b_Object *object = m30->fn_004bec6b( name );
					if ( object )
					{
						((tValueIntStat *)&m60[mfd4])->fn_004cf5ac( 0 );
						object->vfunction53();
						tFormatStr format;
						tString text;
						format.mTag( "Weapon", mc18[mfd4]->vfunction13() );
						format.mGenFormattedStr( text, messages->mGetString( mfd8 ) );
						if ( board )
						{
							text += "\n";
							board->fn_0043ae3e( 0, text );
						}
					}
					else
						mfdc = 0;
				}
				else
				{
					ship->field_0xad4->vfunction18( 1 );
					vfunction13();
					fn_0048f0d6();
					mfd8++;
				}
			}
			if ( mfd8 != 6 )
			{
				tString message( messages->mGetString( mfd8 ) );
				message += "\n";
				if ( board )
					board->fn_0043ae3e( 0, message );
				if ( mfd8 == 3 && m38 )
				{
					char name[0x64];
					strcpy( name, "PlayerSchem." );
					for ( int i = 0; i < 6; i++ )
					{
						strcpy( name + 12, g_0084fe30[i] );
						fn_004a9d1b_Object *object = m38->fn_004bec6b( name );
						if ( object )
							object->vfunction49( 0 );
						strcpy( name + 12, g_0084fe30[i + 6] );
						object = m38->fn_004bec6b( name );
						if ( object )
							object->vfunction49( 0 );
					}
					m38->vfunction42();
				}
				mfd8++;
			}
			if ( mfd8 == 8 )
				mfd0 = 0;
		}
	}
	if ( messages )
		delete messages;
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
		if ( mc18[param_1]->vfunction64() )
		{
			if ( mc18[param_1]->isKind8ToE() )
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

// FUNCTION: STARFLEETOP 0x004a8b06
void tShadowPlayer::fn_004a8b06()
{
	if ( m30 && m2c )
	{
		long id = ((tEntityShip *)m2c)->vfunction12();
		long fromID = ((tEntityShip *)m2c)->fID;
		float distance = gObject_008e1060.fn_004246ab( fromID, id );
		tEntity *other = gObject_008e1060.fn_lookup( id );
		tPhysicalEntity *physical = gObject_008e1060.fn_00424a24( other );
		float speed = 0.0f;
		if ( physical )
			speed = physical->vfunction63() * 0.1f;
		g_00968d3c->vfunction2();
		tStringGroupTag *messages = new tStringGroupTag( "Powerup" );
		long flags[106];
		long totals1[106];
		long totals2[106];
		long totals3[106];
		long counts[106];
		for ( int n = 0; n < 106; n++ )
		{
			counts[n] = 0;
			totals3[n] = 0;
			totals2[n] = 0;
			totals1[n] = 0;
			flags[n] = 0;
		}
		for ( int i = 0; i < 25; i++ )
		{
			if ( mc18[i] && mc18[i]->m136 )
			{
				long kind = mc18[i]->vfunction13();
				long count = mc18[i]->vfunction106();
				counts[kind] += count;
				unsigned char level = mc18[i]->vfunction112( distance );
				if ( ( mc18[i]->vfunction132( (long)other ) && level < 0xff ) || mc18[i]->vfunction28() )
				{
					int hits = 0;
					for ( int j = 0; j < count; j++ )
					{
						if ( mc18[i]->vfunction135( j ) <= 0.000001f )
							hits++;
					}
					totals3[kind] = (long)( mc18[i]->vfunction116( level ) * (float)hits + totals3[kind] );
					totals2[kind] = (long)( mc18[i]->vfunction118( level ) * (float)hits + totals2[kind] );
					totals1[kind] = (long)( mc18[i]->vfunction113( distance, 0, 0 ) * (float)hits + totals1[kind] );
					flags[kind] = mc18[i]->vfunction134();
				}
			}
		}
		char text[0x80] = "";
		long color = g_007a0fc8;
		if ( g_00918734 )
		{
			sprintf( text, "%d", ((tEntityShip *)m2c)->fn_00414d69() );
			tString name( text );
			tString line;
			tStringGroupTag *tags = new tStringGroupTag( "HUDText" );
			if ( tags )
			{
				line = tags->mGetString( 5 );
				delete tags;
			}
			line = line + name;
			g_00968d3c->vfunction4( line.mWideStr(), &color );
		}
		if ( other )
		{
			color = g_007a0fc0;
			tString first;
			tString second;
			tStringGroupTag *tags = new tStringGroupTag( "HUDText" );
			if ( tags )
			{
				first = tags->mGetString( 6 );
				second = tags->mGetString( 7 );
				delete tags;
			}
			sprintf( text, "%.1f, ", distance * 0.1f );
			first = first + text;
			sprintf( text, "%.1f", speed );
			second = second + text;
			tString both( first + second );
			g_00968d3c->vfunction4( both.mWideStr(), &color );
			long defenseShift = 0;
			long attackShift = ((fn_004a99eb_Object *)((tObject_0042496f *)m2c)->field_0xad4)->vfunction111( 0 );
			if ( m2c )
			{
				tSensorGroupSystem *sensors = ((fn_004a99eb_Object *)((tObject_0042496f *)m2c)->field_0xad4)->vfunction85();
				if ( sensors )
					defenseShift = sensors->fn_0043edd8();
			}
			if ( !g_00c38458 )
			{
				sprintf( text, "Defense Shift : %d", defenseShift );
				both = text;
				g_00968d3c->vfunction4( both.mWideStr(), &g_007a0fc4 );
				sprintf( text, "Attack Shift : %d", attackShift );
			}
			else
			{
				sprintf( text, "Verteidigung's Bonus : %d", defenseShift );
				both = text;
				g_00968d3c->vfunction4( both.mWideStr(), &g_007a0fc4 );
				sprintf( text, "Angriffsstrafe : %d", attackShift );
			}
			both = text;
			g_00968d3c->vfunction4( both.mWideStr(), &color );
		}
		else
			g_00968d3c->vfunction3( "", &color );
		for ( int k = 0; k < 106; k++ )
		{
			long n = counts[k];
			if ( n > 0 )
			{
				if ( flags[k] )
					color = g_007a0fc0;
				else
					fn_004ab699( (unsigned char *)&color );
				tFormatStr format;
				tString part1;
				tString part2;
				tString part3;
				char buffer[0x80];
				format.mTag( "Weapon", k );
				format.mGenFormattedStr( part2, messages->mGetString( 8 ) );
				sprintf( buffer, "%dX ", n );
				part3 = buffer;
				sprintf( buffer, " %d-%d (%d) ", totals3[k], totals2[k], totals1[k] );
				part1 = buffer;
				part3 = part3 + part2;
				part3 = part3 + part1;
				g_00968d3c->vfunction4( part3.mWideStr(), &color );
			}
		}
		if ( messages )
			delete messages;
	}
}

// FUNCTION: STARFLEETOP 0x004a92a1
void tShadowPlayer::vfunction12()
{
	mfe0 = 0;
	fn_004ca9ff( 0 );
	tEntity *entity = g_008e1060.mGetPlayersControledEntity();
	void *ship = m28;
	if ( ship != entity )
	{
		mfe0 = -1;
		mfe4 = 1;
		vfunction6( (long)entity );
		// Match the original null-entity jump to the shared final update,
		// keeping the normal entity path out of an extra conditional.
		if ( !entity )
			goto finish;
		if ( ship )
			fn_0048f0d6();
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
	if ( entity )
		fn_004a8b06();

finish:
	if ( mfe4 )
	{
		long result = mfe0;
		if ( result > -1 )
		{
			mfe4 = 0;
			fn_004d33a8( 0x1009b, result );
		}
	}
	long overlay = m34;
	g_0092df08 = (long)m30;
	g_0092df04 = overlay;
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

// Keep the shadow constructors together: their implicit destructors must have one
// code-generation owner, including tShadowBase's exception-unwind cleanup.
// MATCH-ONLY: tShadowTarget's constructor (STARFLEETOP 0x004a943b) has the constructors of
// tValueBase and tNotifier expanded inline, which unsorted/tValueBase.h declares out of line.
// The third tValue<long> member (m1044) calls tNotifier's out of line (0x004365cd).
inline tNotifier::tNotifier()
{
}

inline tValueBase::tValueBase()
{
}

// HYPOTHESIS: these three stores are one inline step in the original: 0x004a96c5 repeats them in
// the same order, and only with one more inline call here does VC6 stop expanding tNotifier's
// constructor at the third value, as the original does.
inline void fn_004a943b_reset( tShadowTarget *aTarget )
{
	aTarget->mfdc = 0;
	aTarget->mfd4 = 0xd;
	aTarget->mfd8 = 0xd;
}

// FUNCTION: STARFLEETOP 0x004a943b
tShadowTarget::tShadowTarget()
{
	mfd0 = 0;
	fn_004a943b_reset( this );
	mf9c.vfunction4( 1.0f );
	mf9c.vfunction3( 0.0f );
	mfe8 = 0;
	((tValueIntStat *)&m1004)->fn_004cf594( 0x1a );
	((tValueIntStat *)&m1004)->fn_004cf5ac( 0x1a );
	m1004.fn_004cf5c4( 0.0f );
	m3c = -1;
	m1060.fn_004a68e2( &m1028 );
	m1060.vfunction3( "EnemyMarines" );
	m10b0.fn_004a68e2( &m1044 );
	m10b0.vfunction3( "FriendlyMarines" );
}

// Inline, as in the original: the constructor above calls the out-of-line copy, and the call takes
// its share of what VC6 expands there. The vftable is stored before the value's members, so they
// are set in the body.
// FUNCTION: STARFLEETOP 0x004a95bb
inline tValueCaptureStat::tValueCaptureStat()
{
	m18.m00 = 0x1a;
	m18.m04 = 0x1a;
	m18.m08 = 0.0f;
}

// FUNCTION: STARFLEETOP 0x004a95db ??_GtShadowTarget@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004a95f7 ??1tShadowTarget@@UAE@XZ
