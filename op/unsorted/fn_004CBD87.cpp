#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "Tiger/tFormatStr.h"

// FUNCTION: STARFLEETOP 0x004cbd87
void fn_004cbd87(const char* spec, int index, tString& result)
{
    tStringGroupTag tag((char*)spec);
    result = tag.mGetString(index);
}

// FUNCTION: STARFLEETOP 0x004cbdae
void fn_004cbdae(const char* spec, int index, const char* name, const tString& value, tString& result)
{
    tFormatStr format;
    tString valueCopy(value);
    format.mTag((char*)name, valueCopy);
    tStringGroupTag tag((char*)spec);
    tString formatString(tag.mGetString(index));
    tString formatted;
    format.mGenFormattedStr(formatted, formatString);
    result = formatted;
}
