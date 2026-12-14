//	tPhaserBPanel.cpp: tPhaserBPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"

// vtable 0x007a06c4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x00491249).
class tPhaserBPanel : public tArea6Panel
{
public:
	virtual void vfunction7();							// slot 6
};



// FUNCTION: STARFLEETOP 0x004912eb
void tPhaserBPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "phaserBgauge2" );
	case 1:
		fn_004d3340( "phaserBgauge3" );
	case 2:
		fn_004d3340( "phaserBgauge4" );
	}
}
