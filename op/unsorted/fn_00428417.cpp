// Unit:      unsorted/fn_00428417.cpp
// Functions: 0x00428417 to 0x00428e53, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#define FN_004E2895_TABLE_COPIES 1	// MATCH-ONLY: 0x004288d1 calls the two members it declares
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tTransporterHoldItem.h"
#include "unsorted/tState_Tactical.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tAIWeaponOfficer.h"
#include "unsorted/tDroneRack.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_00514f8b_owner.h"
#include "unsorted/fn_005249c5_List.h"

void __stdcall fn_005248bf(float, float);
float __fastcall fn_00528a88(const float* value);

extern const float g_00797068;
extern const float g_00798360;
extern float g_007962f4;
extern float g_007962f8;	// 10.0f
extern const float g_00798364;	// 270.0f
extern const float g_00798368;
extern const float g_0079836c;
extern const float g_00798370;
extern const float g_00798374;
extern const float g_00798378;	// 90.0f
extern const float g_0079837c;
extern const float g_00798380;

// FUNCTION: STARFLEETOP 0x00428417
void tTransporterHoldItem::fn_00428417( nDataStore::tOutput& output )
{
	output << (int32u)m_0c << (int32u)m_10;
}

// The library's vector<unsigned char>::insert( iterator, const_iterator, const_iterator ), which
// tBuffer::Write calls. DataStoreBuffer.h declares the specialization.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00428430
template<> void std::vector< unsigned char >::insert( iterator _P, const_iterator _F, const_iterator _L )
{
	size_type _M = 0;
	_Distance( _F, _L, _M );
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Q = _Ucopy( _F, _L, _Q );
		_Ucopy( _P, _Last, _Q );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ucopy( _F + ( _Last - _P ), _L, _Last );
		copy( _F, _F + ( _Last - _P ), _P );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		copy( _F, _L, _P );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; VC6 emits the specialization above only in a unit that uses it.
void fn_00428430_use( std::vector< unsigned char >* bytes, const unsigned char* first, const unsigned char* last )
{
	bytes->insert( bytes->end(), first, last );
}

#include "unsorted/fn_004285dd_Holder.h"








// HYPOTHESIS: a global matrix, built with the default mode; its name is not known.
// FUNCTION: STARFLEETOP 0x004285cb
tMatrix g_008f52d0;

// FUNCTION: STARFLEETOP 0x004285dd
fn_004285dd_Holder::fn_004285dd_Holder()
{
	m_00 = 0;
	m_04 = g_00798360;
	m_08 = -1;
	m_0c = -1;
	m_10 = 0.0f;
	for( int i = 0; i < 25; i++ )
	{
		m_14[i] = 0;
	}
}

// HYPOTHESIS: a class that nothing names: a range of directions (its two limits, which 0x005248bf
// stores) and its number.
struct fn_0042874c_Holder
{
	short m_00[2];
	int m_04;
	fn_0042874c_Holder( int a, float b, float c );
};

// HYPOTHESIS: ten ranges of directions; the array has no name.
// MATCH-ONLY: the initial values are a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_008f5280_VALUE { \
	fn_0042874c_Holder( 0, g_00798380, g_007962f8 ), \
	fn_0042874c_Holder( 1, g_007962f8, g_0079837c ), \
	fn_0042874c_Holder( 2, g_0079837c, g_00798378 ), \
	fn_0042874c_Holder( 3, g_00798378, g_00798374 ), \
	fn_0042874c_Holder( 4, g_00798374, g_00798370 ), \
	fn_0042874c_Holder( 5, g_00798370, g_0079836c ), \
	fn_0042874c_Holder( 6, g_0079836c, g_00798368 ), \
	fn_0042874c_Holder( 7, g_00798368, g_00798364 ), \
	fn_0042874c_Holder( 8, g_00798364, g_007962f4 ), \
	fn_0042874c_Holder( 9, g_007962f4, g_00798380 ) }
// FUNCTION: STARFLEETOP 0x0042860b
fn_0042874c_Holder g_008f5280[10] = g_008f5280_VALUE;

// FUNCTION: STARFLEETOP 0x0042874c
fn_0042874c_Holder::fn_0042874c_Holder( int a, float b, float c )
{
	fn_005248bf( b, c );
	m_04 = a;
}

// HYPOTHESIS: the callee at 0x004d6eb6 is the base class's constructor; nothing names either class.
#include "unsorted/fn_004d6eb6_Base.h"





struct fn_00428771_Holder : public fn_004d6eb6_Base
{
	int m_14;
	char m_18[10];
	fn_00428771_Holder( int a );
};

// FUNCTION: STARFLEETOP 0x00428771
fn_00428771_Holder::fn_00428771_Holder( int a )
{
	m_14 = a;
	for( int i = 0; i < 10; i++ )
	{
		m_18[i] = 0;
	}
}

// HYPOTHESIS: a constructor of a class that nothing names, and the types of what it stores.
struct fn_00428791_Holder : public fn_00428771_Holder
{
	int m_24;
	int m_28;
	float m_2c;
	float m_30;
	float m_34;
	fn_00428791_Holder( int a, int b, float c, float d, float e );
};

// FUNCTION: STARFLEETOP 0x00428791
fn_00428791_Holder::fn_00428791_Holder( int a, int b, float c, float d, float e )
	: fn_00428771_Holder( 0 )
{
	m_24 = a;
	m_28 = b;
	m_2c = c;
	m_30 = d;
	m_34 = e;
}

// HYPOTHESIS: the callee at 0x004d6ec7 is a member's constructor; nothing names either class.
// It is the one tBaseWeapon holds at +0x148.
#include "unsorted/fn_004e2895_field148_type.h"



struct fn_004287c3_Holder : public fn_00428771_Holder
{
	fn_004e2895_field148_type m_24;
	fn_004287c3_Holder();
};

// FUNCTION: STARFLEETOP 0x004287c3
fn_004287c3_Holder::fn_004287c3_Holder()
	: fn_00428771_Holder( 1 )
{
}

#include "unsorted/fn_00524933.h"

// MATCH-ONLY: the original has a member array of fn_004e2895_field148_type at +0x174; the shared
// header keeps its bytes, so the elements are constructed here in place.
// FUNCTION: STARFLEETOP 0x004287d9
fn_004288d1_Object::fn_004288d1_Object( tEntityShip *pShip )
	: fn_004288d1_Data( pShip )
{
	int i;
	for( i = 0; i < 10; i++ )
	{
		((fn_004e2895_field148_type *)field_174[i])->fn_004e2895_field148_type::fn_004e2895_field148_type();
	}
	fn_00524933_Entry *entries[10];
	for( i = 0; i < 10; i++ )
	{
		entries[i] = (fn_00524933_Entry *)&g_008f5280[i];
	}
	field_20dc = (fn_004afa40_Array *)new fn_00524933( entries, 10 );
	for( i = 0; i < 25; i++ )
	{
		field_6c[i] = 0;
		field_d0[i] = 0;
		field_08[i] = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00428888
fn_004288d1_Object::~fn_004288d1_Object()
{
	if( field_20dc )
	{
		delete field_20dc;
	}
	for( int i = 0; i < 25; i++ )
	{
		if( field_6c[i] )
		{
			delete field_6c[i];
		}
		if( field_d0[i] )
		{
			delete field_d0[i];
		}
	}
}

// MATCH-ONLY: the function below reads the type into a temporary first, as an inline member of
// tBaseWeapon would; it is a free function here to leave the weapons' header, which many units
// include, as it is.
inline int fn_004288d1_type( const tBaseWeapon *weapon ) { return weapon->fWeaponType; }

// HYPOTHESIS: not exact in one instruction: the store of field_18[j] has its base and index
// registers the other way round. Tried, same score: the constructor's own class for the table, an
// inline setter, a local pointer to the array, *( j + array ), a bool array with an unsigned index,
// one-byte struct elements, a table pointer declared before j, an inline operator[], ( (char *)table )[0x18 + j].
// FUNCTION: STARFLEETOP 0x004288d1
void fn_004288d1_Object::fn_004288d1()
{
	if( !field_04 )
	{
		field_04 = true;
		tBaseWeapon **weapons = (tBaseWeapon **)field_00->field_ad4->vfunction57();
		for( int i = 0; i < 25; i++ )
		{
			if( weapons[i] )
			{
				fn_004e2895_field148_type *ranges = (fn_004e2895_field148_type *)weapons[i]->vfunction121();
				if( weapons[i]->vfunction30() )
				{
					if( field_d0[i] )
					{
						delete field_d0[i];
					}
					float damage = weapons[i]->vfunction114( 0, 0, 0 );
					field_d0[i] = (fn_00429130_Source *)new fn_00428791_Holder( 1, fn_004288d1_type( weapons[i] ), damage, g_00797068, 1.0f );
					field_08[i] = (fn_00429103_Table *)field_d0[i];
				}
				else if( weapons[i]->vfunction29() )
				{
					if( field_d0[i] )
					{
						delete field_d0[i];
					}
					tDroneRack *rack = (tDroneRack *)weapons[i];
					unsigned char kind = rack->field_470;
					float speed = 0.0f;
					switch( kind )
					{
					case 0:
						speed = 160.0f;
						break;
					case 1:
						speed = 240.0f;
						break;
					case 2:
						speed = 320.0f;
						break;
					}
					float damage = rack->vfunction114( 0, 0, 0 );
					field_d0[i] = (fn_00429130_Source *)new fn_00428791_Holder( 0, fn_004288d1_type( weapons[i] ), damage, speed, (float)rack->vfunction149() );
					field_08[i] = (fn_00429103_Table *)field_d0[i];
				}
				else
				{
					if( field_6c[i] )
					{
						delete field_6c[i];
					}
					field_6c[i] = (fn_00429130_Entry *)new fn_004287c3_Holder;
					((fn_004e2895_field148_type *)&field_6c[i]->field_24)->fn_004d6eec( *ranges );
					field_08[i] = (fn_00429103_Table *)field_6c[i];
				}
				for( int j = 0; j < 10; j++ )
				{
					if( weapons[i]->vfunction131( fn_004290da( g_008f5280[j].m_00[0] ) - 2 )
						|| weapons[i]->vfunction131( fn_004290da( g_008f5280[j].m_00[1] ) + 2 ) )
					{
						field_08[i]->field_18[j] = 1;
						((fn_004e2895_field148_type *)field_174[j])->fn_004d6fef( *ranges );
					}
				}
			}
		}
		fn_00428b63();
	}
}

// FUNCTION: STARFLEETOP 0x00428b63
void fn_004288d1_Object::fn_00428b63()
{
	if( !field_04 )
	{
		fn_004288d1();
	}
	else
	{
		fn_00419a83_Object **entries = field_00->field_ad4->vfunction57();
		for( int i = 0; i < 25; i++ )
		{
			if( entries[i] )
			{
				((tBaseWeapon *)entries[i])->vfunction123( (float *)field_08[i] );
				if( field_6c[i] )
				{
					((tBaseWeapon *)entries[i])->vfunction122( (fn_004d77ec_type *)&field_6c[i]->field_24, 0, 0 );
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x00428bcc
short* __stdcall fn_00428bcc( int index )
{
	return g_008f5280[index].m_00;
}

// HYPOTHESIS: field_20dc is the fn_005249c5_List 0x004287d9 builds.
// FUNCTION: STARFLEETOP 0x00428bda
int fn_004288d1_Object::fn_00428bda( int aID, int aTargetID )
{
	return g_008f5280[((fn_005249c5_List *)field_20dc)->fn_005249c5( aID, aTargetID )].m_04;
}

// FUNCTION: STARFLEETOP 0x00428bf7
int fn_004288d1_Object::fn_00428bf7( tAngle aDirection )
{
	return g_008f5280[((fn_00524986_RangeList *)field_20dc)->fn_00524986( aDirection )].m_04;
}

#include "unsorted/fn_00428cb5_owner.h"

// FUNCTION: STARFLEETOP 0x00428c10
void fn_00428cb5_owner::fn_00428c10(int param_1, int param_2)
{
	m_134 = param_1;
	((fn_00514f8b_owner *)&m_13c)->fn_00514f8b( (const fn_00514f8b_owner *)param_2 );
	m_160 = 0.0f;
	m_138 = m_13c.field_0x0 == m_134 ? m_13c.field_0x10 : m_13c.field_0x0;
	m_164 = g_008f5280[m_20dc->fn_005249e6( m_134, (int *)&m_13c, &m_16c )].m_04;
	m_168 = ((fn_004d703f_Array *)m_174[m_164])->fn_004d7099( gObject_0096eca8.fn_0052944d( 0.0f, (int *)&m_13c ) );
	m_170 = fn_00428d19();
}

// FUNCTION: STARFLEETOP 0x00428cb5
int fn_00428cb5_owner::fn_00428cb5()
{
	return m_164;
}

#include "unsorted/fn_00428cbc_owner.h"









// FUNCTION: STARFLEETOP 0x00428cbc
char fn_00428cbc_owner::fn_00428cbc()
{
	return m_168;
}

// FUNCTION: STARFLEETOP 0x00428cc3
int8u tObject_00429103::fn_00428cc3( int param_1, float param_2 )
{
	return ((fn_004d703f_Array *)field_174[param_1])->fn_004d7099( param_2 );
}

// FUNCTION: STARFLEETOP 0x00428ce4
int8u tObject_00429103::fn_00428ce4( int param_1, int param_2, int8u param_3 )
{
	return field_6c[param_1]->field_24.fn_004d7099( ((fn_004d703f_Array *)field_174[param_2])->fn_004d707c( param_3 ) );
}

// HYPOTHESIS: m_168 is the range bracket the target is in; this returns how long until it enters
// the one below or above, and keeps which one that is.
// FUNCTION: STARFLEETOP 0x00428d19
float fn_00428cb5_owner::fn_00428d19()
{
	if( m_168 != 0xff )
	{
		int8u lower = 0xff;
		if( m_168 > 0 )
		{
			lower = m_168 - 1;
		}
		int8u upper = m_168 + 1;
		float below = g_00798360;
		float above = g_00798360;
		if( lower != 0xff )
		{
			float range = ((fn_004d703f_Array *)m_174[m_164])->fn_004d707c( lower ) - 1.0f;
			below = gObject_0096eca8.fn_0052954f( m_160, range, (int *)&m_13c );
		}
		if( upper < ((fn_004d77ec_type *)m_174[m_164])->fn_005da49d() )
		{
			float range = ((fn_004d703f_Array *)m_174[m_164])->fn_004d707c( m_168 ) + 1.0f;
			above = gObject_0096eca8.fn_0052954f( m_160, range, (int *)&m_13c );
		}
		if( below != g_00798360 && below < above )
		{
			m_169 = lower;
			return below;
		}
		if( above != g_00798360 )
		{
			m_169 = upper;
			return above;
		}
	}
	m_169 = 0xff;
	return g_00798360;
}

// FUNCTION: STARFLEETOP 0x00428e53
bool fn_00428cb5_owner::fn_00428e53(fn_004285dd_Holder *param_1)
{
	if( m_170 == g_00798360 && m_16c == g_00798360 )
	{
		return false;
	}
	float step;
	if( m_170 < m_16c )
	{
		param_1->m_00 = 2;
		param_1->m_04 = m_170;
		param_1->m_08 = m_164;
		param_1->m_0c = m_169;
		m_160 = m_170;
		m_168 = param_1->m_0c;
		m_170 += fn_00428d19();
	}
	else
	{
		param_1->m_00 = 3;
		param_1->m_04 = m_16c;
		param_1->m_08 = g_008f5280[m_20dc->fn_00524a9c( &step )].m_04;
		m_164 = param_1->m_08;
		float range = gObject_0096eca8.fn_0052944d( param_1->m_04, (int *)&m_13c );
		if( range != -1.0f )
		{
			m_168 = ((fn_004d703f_Array *)m_174[m_164])->fn_004d7099( range );
			param_1->m_0c = m_168;
			m_170 = param_1->m_04 + fn_00428d19();
		}
		else
		{
			m_168 = 0xff;
			param_1->m_0c = -1;
			m_170 = g_00798360;
		}
		m_16c += step;
		m_160 = param_1->m_04;
	}
	if( m_16c > g_00798360 || m_16c > fn_00528a88( (const float *)&gObject_0096eca8 ) )
	{
		m_16c = g_00798360;
	}
	if( m_170 > g_00798360 || m_170 > fn_00528a88( (const float *)&gObject_0096eca8 ) )
	{
		m_170 = g_00798360;
	}
	param_1->m_10 = 0.0f;
	for( short i = 0; i < 25; i++ )
	{
		param_1->m_14[i] = 0.0f;
		if( ((tObject_00429103 *)this)->field_08[i] && param_1->m_0c != -1 )
		{
			float value = -1.0f;
			int count = ((tObject_00429103 *)this)->fn_004290ee( i );
			for( int j = 0; j < count; j++ )
			{
				if( ((tObject_00429103 *)this)->fn_00429103( param_1->m_04, i, j ) )
				{
					if( value == -1.0f )
					{
						value = ((tObject_00429103 *)this)->fn_00429130( i, m_138, param_1->m_08, param_1->m_0c, param_1->m_04 );
						if( value <= 0.0f )
						{
							break;
						}
					}
					param_1->m_14[i] += value;
					param_1->m_10 += value;
				}
			}
		}
	}
	return true;
}
