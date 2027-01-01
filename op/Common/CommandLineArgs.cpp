// Common/CommandLineArgs.cpp

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: assign( string, pos, n ) of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_SUBSTR	// MATCH-ONLY: substr (0x004029e8) is called, never emitted here
#include <windows.h>
#include <string>
#include "Common/CommandLineArgs.h"

// MATCH-ONLY: the counted insert (0x00404695) is called, never emitted here.
template<> void std::vector<std::string>::insert( iterator _P, size_type _M, const std::string& _X );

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

// FUNCTION: STARFLEETOP 0x006fde00
void tCommandLineArgs::Setup(const std::string &commandLine)
{
	const char separator = ' ';
	std::string::size_type start = 0;
	std::string::size_type end;

	do
	{
		end = commandLine.find(separator, start);
		m04.push_back(commandLine.substr(start, end == std::string::npos ? end : end - start));
		start = end + 1;
	}
	while (end != std::string::npos);
}

// FUNCTION: STARFLEETOP 0x006fdf20
bool tCommandLineArgs::ParameterPresent(const std::string &parameter) const
{
	std::string::size_type position = m14.find(parameter);

	if (position == std::string::npos)
	{
		return false;
	}

	return true;
}
