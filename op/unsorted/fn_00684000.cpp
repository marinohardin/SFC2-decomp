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
