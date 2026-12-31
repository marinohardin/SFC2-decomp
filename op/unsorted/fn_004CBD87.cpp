#include <stdio.h>
#include "Tiger/tstring.h"
#include "Tiger/tstringtag.h"
#include "Tiger/tFormatStr.h"

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: arranges at exit the empty cleanup at 0x004bd431 for a library static.
// FUNCTION: STARFLEETOP 0x004cbd7b
void fn_004cbd7b()
{
	atexit( fn_004bd431 );
}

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

// FUNCTION: STARFLEETOP 0x004cbe85
void fn_004cbe85(const char* spec, int index, const char* name, long value, tString& result)
{
    tFormatStr format;
    tString valueString;
    valueString.mAppendInt32s(value);
    format.mTag((char*)name, valueString);
    tStringGroupTag tag((char*)spec);
    tString formatString(tag.mGetString(index));
    tString formatted;
    format.mGenFormattedStr(formatted, formatString);
    result = formatted;
}

// FUNCTION: STARFLEETOP 0x004cbf66
void fn_004cbf66(const char* spec, int index, const char* name, float value, tString& result)
{
    tFormatStr format;
    tString valueString;
    char text[64];
    sprintf(text, "%1.2f", value);
    valueString = tString(text);
    format.mTag((char*)name, valueString);
    tStringGroupTag tag((char*)spec);
    tString formatString(tag.mGetString(index));
    tString formatted;
    format.mGenFormattedStr(formatted, formatString);
    result = formatted;
}
