#include "Tiger/twMemoryPart.h"

// MATCH-ONLY: these layout checks sit here because one more declaration in the header changes
// the load order in twmemory.cpp's mResizeHandle and mResizeHandleZeroIt.
typedef char twMemoryPart_fPad28_is_0x28[ (int)&((twMemoryPart *)0)->fPad28 == 0x28 ? 1 : -1 ];
typedef char twMemoryBlock_size_is_0x20[ sizeof( twMemoryBlock ) == 0x20 ? 1 : -1 ];
// HYPOTHESIS: the members' offsets as twmemory.cpp's exact functions read them; no allocation
// of the class is seen, so the size is the end of the last known member.
typedef char twMemoryPart_size_is_0x38[ sizeof( twMemoryPart ) == 0x38 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x0063edc0
void*	twMemoryPart::mCheckMemoryPassThrough( void* blockPtr, void* )
{
	return blockPtr;
}
