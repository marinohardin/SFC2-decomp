// Unit:      unsorted/fn_00684000.cpp
// Functions: 0x00684120 to 0x00684d30, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <utility>
#include "Tiger/tstring.h"

#include "unsorted/fn_00684500_Tree.h"
#define TVISSTATEOBJECT_INLINE_CONSTRUCTOR	// MATCH-ONLY: 0x00684a70 expands its base's constructor















// FUNCTION: STARFLEETOP 0x00684500
void fn_00684500_Tree::fn_00684500(fn_00684500_Node* node)
{
    for (fn_00684500_Node* y = node; y != field_8; node = y) {
        fn_00684500(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

#include "unsorted/fn_006848e0_object.h"







// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006848e0
fn_006848e0_object *fn_006848e0_object::fn_006848e0( unsigned char flags )
{
	value.~pair();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

#include "unsorted/tFleetEntry.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tConnectManager.h"

// MATCH-ONLY: the original inlines this into 0x00684940; the copy at 0x004a0384 is not claimed.
inline void tNotifiee::fn_004a0384()
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	field_0x4 = 0;
}

void fn_006739b0( tNotifiee *aNotifiee, const char *aName );

// FUNCTION: STARFLEETOP 0x00684920
void tVisNotifiee::fn_00684920( const tString &name )
{
	fn_006739b0( this, ((tString &)name).mCharStr() );
}

// FUNCTION: STARFLEETOP 0x00684940
tVisNotifiee::~tVisNotifiee()
{
	const char *name = m08.mCharStr();
	if ( g_00c68b94 )
		g_00c68b94->fn_00671c80( this, name );
}

#include "unsorted/tAsset.h"
#include "Tiger/tStream.h"
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

// FUNCTION: STARFLEETOP 0x006849d0
void tVisObject::fn_006849d0( int a )
{
	if ( a == field_60 )
		return;
	if ( field_60 )
	{
		g_00c69100.fn_006773e0( field_60 );
		field_60 = 0;
		field_4C = 0;
	}
	field_4C = 0;
	if ( a )
	{
		c_tScrollBar_FieldA8 *image = g_00c69100.fn_006770a0( a );
		if ( image )
		{
			field_60 = a;
			fn_0067cf70( (c_tObjBase_Field4C *)image, ( (unsigned int)field_40 >> 1 ) & 1 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00684a30
tStream& tControlAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	field_60.fn_0067f5d0( s );
	return s;
}

// FUNCTION: STARFLEETOP 0x00684a50
tStream& tControlAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	field_60.fn_0067f6e0( s );
	return s;
}

#include "unsorted/tControl.h"

// FUNCTION: STARFLEETOP 0x00684a70
tControl::tControl()
{
	field_e0 &= ~7;
	field_40 |= 8;
	field_70 = 0;
}

// FUNCTION: STARFLEETOP 0x00684bb0
tSpriteCntl::tSpriteCntl()
{
	field_04_0 = 0;
	field_04_1 = 0;
}

// FUNCTION: STARFLEETOP 0x00684c00
c_00684c00::c_00684c00()
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
			field_00[ i ][ j ].field_00_29 = 1;
}

// FUNCTION: STARFLEETOP 0x00684c30
tStream& c_00684c00::fn_00684c30( tStream& s )
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
		{
			unsigned short* p = (unsigned short*)&field_00[ i ][ j ];
			s.fn_slot2( p, 4 );
			if ( s.fSwap )
			{
				unsigned short hi = p[1];
				unsigned short lo = p[0];
				p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
				p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
			}
		}
	return s;
}

// FUNCTION: STARFLEETOP 0x00684c90
tStream& c_00684c00::fn_00684c90( tStream& s )
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
			s << *(unsigned long*)&field_00[ i ][ j ];
	return s;
}

// FUNCTION: STARFLEETOP 0x00684cf0
void c_00684c00::fn_00684cf0( const c_00684c00& x )
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
			if ( field_00[ i ][ j ].fn_IsSet() )
				field_00[ i ][ j ] = x.field_00[ i ][ j ];
}
