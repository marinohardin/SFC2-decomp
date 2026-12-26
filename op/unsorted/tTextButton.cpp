// Unit:      unsorted/tTextButton.cpp
// Functions: 0x006867f0 to 0x00686c20, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define tButtonAsset_strings 1	// the button asset's members, not bytes
#define fn_0068a440_Object_draw 1	// fn_0068a440_Object.h declares the member called here

#include "unsorted/fn_0068a440_Object.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tTextButton.h"
#include "unsorted/fn_006868b0.h"

// HYPOTHESIS: the type: 0x30 bytes lie between this and the next known global, 0x00c69338.
extern c_00684c00 g_00c69308;

int fn_00675ec0( const tString& name );	// defined in unsorted/tCastMgr.cpp

// FUNCTION: STARFLEETOP 0x006867f0
void tTextButton::vfunction8( const tRect *area )
{
	field_140.fn_00684d30( this, area );
	tRect rect( field_170 );
	rect.mOffset( field_34.left, field_34.top );
	if ( field_68 & 0x10 )
		rect.mOffset( 1, 1 );
	field_178.fn_0068a7f0( this, field_1b4, rect, area );
	tObjBase::vfunction8( area );
}

// FUNCTION: STARFLEETOP 0x006868b0
fn_006868b0::fn_006868b0( const tRect *rect )
{
	field_00 = rect->left;
	field_02 = rect->top;
	field_04 = rect->right;
	field_06 = rect->bottom;
}

// FUNCTION: STARFLEETOP 0x00686b50
void tTextButton::vfunction37( tAsset *asset )
{
	tControl::vfunction37( asset );
	tTextButtonAsset *button = dynamic_cast< tTextButtonAsset * >( asset );
	if ( button )
	{
		field_e4 = button->field_EC;
		field_10c = button->field_114;
		if ( field_10c == 0 && field_e4.mStrLen() )
			field_10c = fn_00675ec0( field_e4 );
		field_34.mSet( 0, 0, button->field_148, button->field_14A );
		field_140 = button->field_118;
		field_140.fn_00684cf0( g_00c69308 );
		fn_006868e0( button->field_B0 );
	}
}

// FUNCTION: STARFLEETOP 0x00686c20
bool tTextButton::vfunction48( const tString &text )
{
	field_1b4 = text;
	if ( field_0C && !field_34.mIsEmpty() )
		field_0C->vfunction32( &field_34 );
	return true;
}
