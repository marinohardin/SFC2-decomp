//	tMultiFusionPanel.cpp: tMultiFusionPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_FUSION", the panel's name.
extern const char *g_0084d178;

// vtable 0x007a043c: slots 4 0x004941d7, 6, 7 0x004940c1 and 8 0x00494175 overridden.
class tMultiFusionPanel : public tMultiplePanel
{
public:
	virtual void vfunction7();							// slot 6
	virtual void vfunction8();							// slot 7
};

// MATCH-ONLY: inlined at both uses in the original, which has no address for it. The radio's
// value for one weapon.
__forceinline int fn_fusionMode( tBaseWeapon *pWeapon )
{
	if ( pWeapon->vfunction64() )
	{
		char type = pWeapon->vfunction66();
		if ( type == 1 )
			return 3;
		return type == 7 ? 4 : 2;
	}
	return 1;
}

// FUNCTION: STARFLEETOP 0x004940c1
void tMultiFusionPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d178;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = fn_fusionMode( pWeapon );
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = fn_fusionMode( pWeapon );
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_FUSION", "FusionRadio", mode );
}

// FUNCTION: STARFLEETOP 0x004941a7
void tMultiFusionPanel::vfunction7()
{
	fn_004d3340( "fusiongauge1" );
	fn_004d3340( "fusiongauge2" );
	fn_004d3340( "fusiongauge3" );
	fn_004d3340( "fusiongauge4" );
}
