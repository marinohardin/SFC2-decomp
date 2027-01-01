#include <stdlib.h>
#include "unsorted/g_00c39e48_Owner.h"
#include "unsorted/g_00c39e30_Owner.h"
#include "unsorted/g_00c39e20_Owner.h"
#include "unsorted/g_00c39e10_Owner.h"

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x006001f2
void fn_006001f2()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00600247
// FUNCTION: STARFLEETOP 0x0060023b
// FUNCTION: STARFLEETOP 0x00600208
fn_00600208_string g_00c39e48_Owner::g_00c39e48 = "BriefingSP";

// FUNCTION: STARFLEETOP 0x006002ad
// FUNCTION: STARFLEETOP 0x006002a1
// FUNCTION: STARFLEETOP 0x0060026e
fn_00600208_string g_00c39e30_Owner::g_00c39e30 = "DebriefingSP";

// FUNCTION: STARFLEETOP 0x00600313
// FUNCTION: STARFLEETOP 0x00600307
// FUNCTION: STARFLEETOP 0x006002d4
fn_00600208_string g_00c39e20_Owner::g_00c39e20 = "BriefingMultiMeta";

// FUNCTION: STARFLEETOP 0x00600379
// FUNCTION: STARFLEETOP 0x0060036d
// FUNCTION: STARFLEETOP 0x0060033a
fn_00600208_string g_00c39e10_Owner::g_00c39e10 = "DebriefingMP";
