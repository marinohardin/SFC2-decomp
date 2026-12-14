//	tMissilePanel.cpp: tMissilePanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tDroneRack.h"

#include "unsorted/tArea6Panel.h"

// vtable 0x007a05e4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004908a3). The weapon
// at +4 is a drone rack here, whose long at +0x474 is the one read.
class tMissilePanel : public tArea6Panel
{
public:
	virtual void vfunction7();							// slot 6
};



// FUNCTION: STARFLEETOP 0x0049086e
void tMissilePanel::vfunction7()
{
	switch ( static_cast<tDroneRack *>( field_04 )->field_474 )
	{
	case 1:
		fn_004d3340( "A6_Missilegauge2" );
	case 2:
		fn_004d3340( "A6_Missilegauge3" );
	case 3:
		fn_004d3340( "A6_Missilegauge4" );
	}
}
