#include "unsorted/tObject_0090b730.h"

// HYPOTHESIS: probably the constructor of an unidentified class (this in ecx, returned in eax);
// written __fastcall with byte offsets. The widths of the stores are the original's, the member
// meanings are unknown.
// FUNCTION: STARFLEETOP 0x004309ad
void* __fastcall fn_004309ad( void* object )
{
	char* p = (char*)object;
	*(short*)p = 0;
	p[2] = 0;
	p[3] = 0;
	p[4] = 0;
	*(short*)(p + 6) = 0;
	p[8] = gObject_0090b730.fn_0060ca7d();
	p[9] = 0;
	return object;
}
