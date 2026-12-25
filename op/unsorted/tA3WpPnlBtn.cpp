// Unit:      unsorted/tA3WpPnlBtn.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tA3WeaponButton.h"
#include "unsorted/tButtonAsset.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

extern tUIStage g_0092e4a0;
extern const char *g_00854964[];	// the names of the buttons' assets, "A3_WEAP_DEFEND" first

// HYPOTHESIS: the class of the object at tA3WpPnlBtn +0x184, which 0x004d6863 is called on; neither
// the symbol table nor RTTI names it. The argument's type is not known.
class fn_004d6863_owner
{
public:
	void fn_004d6863( int n );
};

// FUNCTION: STARFLEETOP 0x004c9a98
void tA3WpPnlBtn::vfunction51( int n )
{
	vfunction21( n );
}

// HYPOTHESIS: 0x004d4687 takes the name and returns the asset's id; tUIStage.h declares both with
// other types.
// FUNCTION: STARFLEETOP 0x004c9aa4
void tA3WpPnlBtn::vfunction52( int index, tA3WeaponButton *button )
{
	field_184 = (fn_004d6863_owner *)button;
	field_180 = index;
	int id = (int)g_0092e4a0.fn_004d4687( (long)g_00854964[ field_180 ] );
	tAsset *asset = (tAsset *)g_00c69100.fn_00677060( id );
	tValueBtnAsset *btn = dynamic_cast< tValueBtnAsset * >( asset );
	if ( btn )
	{
		field_48 = id;
		vfunction15( false );
		field_140 = btn->field_118;
		field_144.fn_004c99f4( &btn->field_11C );
		field_144.fn_006860f0( this );
		field_144.fn_00685fc0( this );
		vfunction49( false );
	}
}

// FUNCTION: STARFLEETOP 0x004c9b48
void tA3WpPnlBtn::vfunction43( int n )
{
	if ( field_184 && !field_17c )
	{
		field_184->fn_004d6863( field_180 );
	}
}
