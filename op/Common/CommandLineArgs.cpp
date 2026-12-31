// Common/CommandLineArgs.cpp

#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include <windows.h>
#include <string>

#include "Common/CommandLineArgs.h"

// FUNCTION: STARFLEETOP 0x006fdb40
// FUNCTION: STARFLEETOP 0x006fdb30
// FUNCTION: STARFLEETOP 0x006fdb20
tCommandLineArgs::iAutoPtr tCommandLineArgs::g_00c7f8b8;

// FUNCTION: STARFLEETOP 0x006fdb80
tCommandLineArgs *tCommandLineArgs::Instance(void)
{
	if (g_00c7f8b8.get() == 0)
	{
		g_00c7f8b8 = iAutoPtr(new tCommandLineArgs);
	}

	return g_00c7f8b8.get();
}

// FUNCTION: STARFLEETOP 0x006fdc50
tCommandLineArgs::tCommandLineArgs()
	: m14(GetCommandLineA())
{
}

// FUNCTION: STARFLEETOP 0x006fdd20
// FUNCTION: STARFLEETOP 0x006fdd40
tCommandLineArgs::~tCommandLineArgs()
{
}
