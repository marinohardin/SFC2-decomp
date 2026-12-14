//	tPlasmaPanel.cpp: tPlasmaPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"

// vtable 0x007a0724: tArea6Panel's slots 3, 4 and 6 overridden (slot 3 0x00491726, slot 4
// 0x0049189e).
class tPlasmaPanel : public tArea6Panel
{
public:
	virtual void vfunction7();							// slot 6
};


// FUNCTION: STARFLEETOP 0x00491770
void tPlasmaPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "plasmagauge2" );
	case 1:
		fn_004d3340( "plasmagauge3" );
	case 2:
		fn_004d3340( "plasmagauge4" );
	}
}
