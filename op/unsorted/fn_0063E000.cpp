#include "Tiger/twMemoryPart.h"

// MATCH-ONLY: this layout check sits here because one more declaration in the header changes
// the load order in twmemory.cpp's mResizeHandle and mResizeHandleZeroIt.
typedef char twMemoryPart_fPad28_is_0x28[ (int)&((twMemoryPart *)0)->fPad28 == 0x28 ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x0063edc0
void*	twMemoryPart::mCheckMemoryPassThrough( void* blockPtr, void* )
{
	return blockPtr;
}
