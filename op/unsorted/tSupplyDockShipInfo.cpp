//	tSupplyDockShipInfo.cpp: tSupplyDockShipInfo's members outside every evidenced unit
//	(original file unknown).

#include "unsorted/tSupplyDockShipInfo.h"
#include "unsorted/fn_004D3143.h"

// HYPOTHESIS: shows the item panel of the given index; m16c and m170 hold names.
// FUNCTION: STARFLEETOP 0x00487eff
long tSupplyDockShipInfo::fn_00487eff( long panel )
{
	if( panel != -1 && m15c[panel] )
	{
		if( panel == m224 )
			return m224;
		fn_00487f68();
		m224 = panel;
		m15c[panel]->vfunction1();
	}
	fn_004d3564( (const char *) m16c, (const char *) m170, m224 + 1 );
	return m224;
}
