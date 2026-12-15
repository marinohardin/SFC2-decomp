#include "Tiger/taudiopriority.h"

// FUNCTION: STARFLEETOP 0x004359a7
// HYPOTHESIS: the parameter and the slot targets are read from the bytes (+0x30 then +0x2c).
void tAudioPriorityManagerPart::vfunction15( long arg )
{
	mGetAudioFileClassPtrFromHandle( mGetAudioFileClassHandleFromReference( arg ) );
}
