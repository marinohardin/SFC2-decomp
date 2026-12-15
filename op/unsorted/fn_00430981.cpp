#include <vector>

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

// HYPOTHESIS: the object at 0x008f5b08, whose constructor is at 0x00430ae7; no constructor,
// vtable or symbol names its class, and only the constructor is declared. tNetControl.cpp reads
// the strings at 0x008f5b08 and 0x008f5b14 and the fields up to 0x008f5b90, which probably lie
// inside it.
class fn_00430ae7_Object
{
public:
	fn_00430ae7_Object(); ~fn_00430ae7_Object();
};
// FUNCTION: STARFLEETOP 0x00430a16
// FUNCTION: STARFLEETOP 0x00430a0c
fn_00430ae7_Object g_008f5b08;

// HYPOTHESIS: a global std::vector; the element type is unknown.
// FUNCTION: STARFLEETOP 0x00430ab4
std::vector<void*> g_008f5af8;

// HYPOTHESIS: only the constructor is declared. The exe's RTTI class also has a virtual destructor,
// yet no atexit registration follows this global's initializer, so none is declared here.
class tSFCCallback
{
public:
	tSFCCallback();
};

// FUNCTION: STARFLEETOP 0x00430b87
tSFCCallback g_008f5ac0;
