//	tFlashShuttle.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
#define TVARIMAGEBTN_INLINE_DESTRUCTOR	// MATCH-ONLY
#include "unsorted/tFlashShuttle.h"

// FUNCTION: STARFLEETOP 0x004d6b3d
void tFlashShuttle::vfunction43( tPoint pt )
{
	// MATCH-ONLY: the original calls through the tFlasher part at +0x190 without the base
	// conversion's null check, so the offset is reached from field_8
	tFlasher *flasher = (tFlasher *)((char *)&this->tFlasher::field_8 - 8);
	flasher->vfunction2( false );
	tShuttleButton::vfunction43( pt );
}

// FUNCTION: STARFLEETOP 0x004d6b70
void tFlashShuttle::vfunction30()
{
	// MATCH-ONLY: 0x004d6b70 inlines tControl's two calls before choosing the image.
	field_74.fn_0067f400( (tVisGroup *)this );
	tObjBase::vfunction30();
	int image = 0;
	if ( fn_004ca1e5( &field_144, &image, field_70, true ) )
		fn_006849d0( image );
}

// FUNCTION: STARFLEETOP 0x004d6bb7
tFlashShuttle *fn_004d6bb7()
{
	return new tFlashShuttle;
}

// FUNCTION: STARFLEETOP 0x004d6bec
tFlashShuttle::tFlashShuttle()
{
	field_40 |= 8;
}

// FUNCTION: STARFLEETOP 0x004d6c76 ??_GtFlashShuttle@@UAEPAXI@Z

// The implicit destructor: it expands ~tFlasher and ~tVarImageBtn.
// FUNCTION: STARFLEETOP 0x004d6c92 ??1tFlashShuttle@@UAE@XZ

// The adjustor thunks of the deleting destructor, in the other bases' vftables.
// FUNCTION: STARFLEETOP 0x004d6e73 ??_EtFlashShuttle@@WBBA@AEPAXI@Z

// FUNCTION: STARFLEETOP 0x004d6e7e ??_EtFlashShuttle@@WBJA@AEPAXI@Z
