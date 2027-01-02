// Unit:      unsorted/tStrManagerPart.cpp

#include "Tiger/tStrManagerPart.h"
#include "Tiger/tstring.h"

// MATCH-ONLY: never used; a class derived from the part makes VC6 write the part's vftable, and with it
// the destructor (0x00435ba2, a jump to tPart's) and the deleting destructor 0x00435be6. The member, whose
// constructor is a call, keeps the store of that vftable, as in the string manager's constructor 0x00435ba7.
class fn_emit_00435ba2 : public tStrManagerPart
{
public:
	fn_emit_00435ba2();
	tString text;
};
fn_emit_00435ba2::fn_emit_00435ba2() {}

// FUNCTION: STARFLEETOP 0x00435be6 ??_GtStrManagerPart@@UAEPAXI@Z

// MATCH-ONLY: the value is set by an inline constructor, as a definition with a constant
// initializer is stored in the image and has no startup code.
class g_008ff108_Flag
{
public:
	g_008ff108_Flag() { value = true; }
	bool value;
};

// HYPOTHESIS: a flag set at startup; its name is not known.
// FUNCTION: STARFLEETOP 0x00435c07
g_008ff108_Flag g_008ff108;
