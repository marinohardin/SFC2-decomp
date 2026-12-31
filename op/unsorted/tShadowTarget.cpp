//	tShadowTarget.cpp: tShadowTarget (RTTI); original file unknown.

#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tShadowBase.h"
#include <string.h>
#include "unsorted/tEntity.h"
#include "Source/entity/entity_physical.h"

extern char g_00917e74;
// HYPOTHESIS: a table of the original's names: "Shield1" to "Shield6" come first.
extern const char *g_0084fe30[18];
// HYPOTHESIS: tables of the original's: the names of the kinds of entity (0x004a9803 compares
// them with a class name), the 25 names "Weapon1"... and the name of each kind of weapon.
extern const char *g_0083d300[20];
extern const char *g_0084fdcc[25];
extern const char *g_008501e8[];

extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
// HYPOTHESIS: an unclaimed function of the unit at 0x004a6cd1; takes the player's ship.
long fn_004a6cd1( void *aShip );

// HYPOTHESIS: a global tMatrix at 0x00917e80; its name is not known.
// FUNCTION: STARFLEETOP 0x004a9418
// FUNCTION: STARFLEETOP 0x004a9429
tMatrix g_00917e80;

// FUNCTION: STARFLEETOP 0x004a9695
void tShadowTarget::vfunction8()
{
	tShadowBase::vfunction8();
	fn_00482c00( &mfe8, "ShipRace" );
	fn_00482c00( &m1004, "CaptureData" );
}

// FUNCTION: STARFLEETOP 0x004a96c5
void tShadowTarget::vfunction6( long param_1 )
{
	m28 = (void *)param_1;
	m2c = (long)gObject_008e1060.fn_00424946();
	if ( m28 )
	{
		m5c = ((tObject_0042496f *)m28)->field_0x870;
		long fleet = ((tObject_0042496f *)m28)->field_0x60;
		std::vector<int> *team = gObject_0090be60->fn_00426f1a( fleet );
		if ( team )
		{
			mfe8 = *(long *)( (char *)team + 0xe0 ) + 1;
			if ( mfe8 > 0x13 )
			{
				if ( m5c == 0x18 )
					mfe8 = 0;
				else
					mfe8 = 0x18;
			}
		}
		else
			mfe8 = ((tObject_0042496f *)m28)->field_0x86c + 1;
		m3c = fleet;
		((tValueIntStat *)&m1004)->fn_004cf594( ((tObject_0042496f *)m28)->field_0x86c );
		((tValueIntStat *)&m1004)->fn_004cf5ac( 0x1a );
		m1004.fn_004cf5c4( 0.0f );
	}
	else
	{
		m5c = -1;
		mfe8 = 0;
		((tValueIntStat *)&m1004)->fn_004cf594( 0x1a );
		((tValueIntStat *)&m1004)->fn_004cf5ac( 0x1a );
		m1004.fn_004cf5c4( 0.0f );
	}
	mfdc = 0;
	mfd4 = 0xd;
	mfd8 = 0xd;
	mfe7 = 0;
	mfe4 = 0;
	mfe6 = 0;
	mfe5 = 0;
	fn_004a72a0();
}

// FUNCTION: STARFLEETOP 0x004a9803
void tShadowTarget::vfunction12()
{
	tEntity *entity = gObject_008e1060.fn_00424946();
	m2c = (long)entity;
	if ( entity )
	{
		int id = entity->vfunction12();
		tObject_0042496f *ship = (tObject_0042496f *)gObject_008e1060.fn_0042496f( id );
		if ( (void *)ship != m28 || ( ship && m3c != ship->field_0x60 ) )
			vfunction6( (long)ship );
		if ( !ship )
		{
			m5c = -1;
			tPhysicalEntity *other = gObject_008e1060.fn_004249d3( id );
			if ( other )
			{
				const char *name = (const char *)other->vfunction40();
				for ( int kind = 0x18; kind < 0x2c; kind++ )
				{
					if ( m5c != -1 )
						break;
					if ( stricmp( name, g_0083d300[kind - 0x18] ) == 0 )
						m5c = kind;
				}
			}
		}
	}
	else
		vfunction6( 0 );
	if ( m28 && ((tObject_0042496f *)m28)->field_0xad4 )
	{
		fn_004a9803_Object *system = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction84();
		if ( system )
		{
			m1028 = system->fn_004380e2( 1 );
			m1044 = system->fn_004380e2( 0 );
			m1004.fn_004cf5c4( 1.0f - system->fn_00438105() );
		}
		else
		{
			m1028 = 0;
			m1044 = 0;
			m1004.fn_004cf5c4( 0.0f );
		}
		vfunction30();
		tShadowBase::vfunction12();
		if ( mfd4 <= 6 && m34 && !mfe5 )
		{
			for ( int j = 0; j < 4; j++ )
				mefc[j].fn_004cf5ac( mfd4 );
			mfe5 = 1;
		}
	}
	else
	{
		mf9c.vfunction3( 0.0f );
		m1028 = 0;
		m1044 = 0;
		m1004.fn_004cf5c4( 0.0f );
	}
}

// FUNCTION: STARFLEETOP 0x004a99eb
void tShadowTarget::vfunction9( long param_1 )
{
	if ( param_1 )
	{
		m40 = 0;
		m38 = (fn_004a84df_Object *)param_1;
		if ( m28 && ((tObject_0042496f *)m28)->field_0xad4 )
		{
			me74[0] = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction101();
			me74[1] = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction102();
			me74[2] = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction103();
			me74[3] = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction104();
			me74[4] = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction105();
			me74[5] = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction106();
			for ( int i = 0; i < 18; i++ )
			{
				fn_004a9d1b_Object *object = m38->fn_004bec6b( g_0084fe30[i] );
				if ( i >= 12 )
					m44[i - 12] = object;
				if ( object )
				{
					object->vfunction15( 1 );
					object->vfunction49( 1 );
					object->vfunction51( 0 );
				}
			}
		}
		mfe7 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004a9afe
void tShadowTarget::vfunction11( long param_1 )
{
	tShadowBase::vfunction29( (long *)param_1, (long)m28 );
}

// FUNCTION: STARFLEETOP 0x004a9b0d
void tShadowTarget::vfunction10( long param_1 )
{
	if ( param_1 )
	{
		m30 = (fn_004a84df_Object *)param_1;
		for ( int i = 0; i < 25; i++ )
		{
			fn_004a9d1b_Object *object = m30->fn_004bec6b( g_0084fdcc[i] );
			if ( object )
			{
				fn_004a7639_Object *weapon;
				if ( m28 && ( weapon = ((fn_004a99eb_Object *)((tObject_0042496f *)m28)->field_0xad4)->vfunction148( i + 0x31 ) ) )
				{
					long kind = weapon->vfunction13();
					((tValueIntStat *)&m60[i])->fn_004cf594( kind );
					((tValueIntStat *)&m60[i])->fn_004cf5ac( mfd4 );
					m60[i].fn_004cf42a( 0 );
					m60[i].fn_004cf4e0( weapon->vfunction104() + 1 );
					mc18[i] = weapon;
					object->vfunction15( 1 );
					object->vfunction49( 1 );
					object->vfunction48( g_008501e8[kind] );
				}
				else
				{
					((tValueIntStat *)&m60[i])->fn_004cf594( -1 );
					m60[i].fn_004cf42a( -1 );
					object->vfunction48( 0 );
				}
				object->vfunction51( 0 );
			}
		}
	}
	mfe4 = 0;
	mfe6 = 0;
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

// FUNCTION: STARFLEETOP 0x004a9d1b
void tShadowTarget::vfunction24()
{
	if ( mfd4 <= 0xb )
	{
		if ( !mfe7 )
		{
			if ( m38 )
			{
				for ( int i = 0; i < 6; i++ )
				{
					fn_004a9d1b_Object *object = m38->fn_004bec6b( g_0084fe30[i] );
					if ( object )
						object->vfunction49( 0 );
					else
					{
						char name[80];
						strcpy( name, "OtherShip." );
						strcpy( name + 10, g_0084fe30[i] );
						object = m38->fn_004bec6b( name );
						if ( object )
							object->vfunction49( 0 );
					}
				}
				mfe7 = 1;
			}
			else
				mfd8 = 0xd;
		}
		tShadowBase::vfunction24();
		if ( mfd4 > 4 )
		{
			for ( int i = 0; i < 6; i++ )
			{
				if ( me74[i] )
				{
					if ( mc7c[i] >= 3 )
						mc7c[i] = 3;
					else
						mc7c[i] = 0;
				}
			}
		}
		fn_004a836b( (tEntity *)m2c );
	}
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
			((tValueIntStat *)&m60[param_1])->fn_004cf5ac( state );
		tShadowBase::vfunction28( param_1, 1 );
	}
	else if ( state <= 6 )
	{
		if ( mfe0 < 0 )
		{
			m60[param_1].fn_004cf42a( 0 );
			((tValueIntStat *)&m60[param_1])->fn_004cf5ac( mfd4 );
		}
	}
	else if ( state <= 7 )
	{
		if ( mfe0 < 0 )
		{
			m60[param_1].fn_004cf42a( 0 );
			((tValueIntStat *)&m60[param_1])->fn_004cf5ac( mfd4 );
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

// FUNCTION: STARFLEETOP 0x004a9ecb
void tValueCaptureStat::vfunction2( tCaptureStat param_1 )
{
	m18 = param_1;
	fn_006712c0( 3, 0 );
}
