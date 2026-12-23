//	tTractorPanel.cpp: tTractorPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tArea6Panel.h"
#include "unsorted/tEntityShip.h"	// tTractorSystem
#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/fn_004D3143.h"

long fn_004d33a8( long arg1, long arg2 );
extern const char *g_0084d194;

// vtable 0x007a07a4: tArea6Panel's slots 4 (0x0049302f) and 5 overridden.
class tTractorPanel : public tArea6Panel
{
public:
	tTractorPanel( tTractorSystem *system );
	virtual void vfunction5( int *p );					// 0x0049302f
	virtual void vfunction6();							// 0x0049300d
};

// HYPOTHESIS: the panel keeps the system in the base's weapon pointer.
// FUNCTION: STARFLEETOP 0x00492f2f
tTractorPanel::tTractorPanel( tTractorSystem *system )
{
	field_08 = g_0084d194;
	field_04 = (tBaseWeapon *)system;
	static fn_0040ce21_type marker( "A6 tractor" );
	int mode = system->field_138;
	fn_004d33a8( 0x100d0, 1 - mode );
	fn_004d33a8( 0x100cf, mode );
	if ( !system->vfunction64() )
	{
		fn_004d33a8( 0x100ce, 0 );
	}
	else
	{
		fn_004d33a8( 0x100ce, 1 );
	}
	fn_004d3564( "A6_TRACTOR", "mTractorPower", system->field_c4.m18 );
	fn_004d3564( "A6_TRACTOR", "mTractorRotate", system->field_14c + 1 );
}

// FUNCTION: STARFLEETOP 0x0049300d
void tTractorPanel::vfunction6()
{
	if ( !( (tTractorSystem *)field_04 )->vfunction64() )
	{
		fn_004d33a8( 0x100ce, 0 );
	}
	else
	{
		fn_004d33a8( 0x100ce, 1 );
	}
}
