#include "unsorted/tVertGauge.h"

// FUNCTION: STARFLEETOP 0x004c3e51
void tVertGauge::vfunction37( tAsset *asset )
{
	tGauge::vfunction37( asset );
	field_a1 = 0;
}

// MATCH-ONLY: The deleting destructor needs the empty tVertGauge destructor here.
// Its separate thunk at 0x004c3e84 jumps to tGauge's destructor at 0x004c3f8e.
// FUNCTION: STARFLEETOP 0x004c3e68
tVertGauge::~tVertGauge()
{
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x004c4ca4 ??_EtVertGauge@@WGE@AEPAXI@Z
