#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"

// FUNCTION: STARFLEETOP 0x004cbd87
void fn_004cbd87(const char* spec, int index, tString& result)
{
    tStringGroupTag tag((char*)spec);
    result = tag.mGetString(index);
}
