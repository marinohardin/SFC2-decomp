#include "Tiger/taudiopriority.h"

// FUNCTION: STARFLEETOP 0x004359a7
// HYPOTHESIS: the parameter and the slot targets are read from the bytes (+0x30 then +0x2c).
void tAudioPriorityManagerPart::vfunction15( long arg )
{
	mGetAudioFileClassPtrFromHandle( mGetAudioFileClassHandleFromReference( arg ) );
}

// FUNCTION: STARFLEETOP 0x004359bf
tClassTrackingInfo *tAudioPriorityManagerPart::vfunction16( unsigned long handle )
{
	tSafeArray< tClassTrackingInfo > *array = &f18;
	if ( !array->mIsThisIndexValid( handle ) )
		return 0;
	return array->f04[handle & 0xffff];
}

// HYPOTHESIS: the original expands ~tSafeArray<tClassTrackingInfo> (0x004363a8) here, storing its
// vftable and calling mDeleteAll; the rebuild calls it, as its one definition is out of line in
// unsorted/fn_00436000.cpp.
// FUNCTION: STARFLEETOP 0x004359e9
// FUNCTION: STARFLEETOP 0x00435a05
tAudioPriorityManagerPart::~tAudioPriorityManagerPart( void )
{
}
