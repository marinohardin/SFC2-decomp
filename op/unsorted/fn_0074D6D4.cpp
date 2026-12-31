// Unit:      unsorted/fn_0074D6D4.cpp
// Functions: 0x0074d6d4 to 0x0074deb8, 42 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <fstream>
#include <iostream>
#include <istream>
#include <new>
#include <ostream>
#include <stdio.h>

// The library's members, defined here and in unsorted/fn_0074E000.cpp.
template<> std::wfilebuf::~wfilebuf();
template<> std::wfilebuf* std::wfilebuf::close();
template<> inline void std::wfilebuf::_Init( FILE* file, std::wfilebuf::_Initfl which );

extern std::wfilebuf g_00c80650;
extern std::wfilebuf g_00c805f8;
extern std::wfilebuf g_00c806e0;

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0074d6d4
void fn_0074d6d4()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0074d6e0
void fn_0074d6e0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object that sets up the narrow standard streams; its name is not known.
// FUNCTION: STARFLEETOP 0x0074d700
// FUNCTION: STARFLEETOP 0x0074d6f6
std::ios_base::Init g_00c80579;

// HYPOTHESIS: the object that sets up the wide standard streams; its name is not known.
// FUNCTION: STARFLEETOP 0x0074d72a
// FUNCTION: STARFLEETOP 0x0074d720
std::_Winit g_00c80578;

// HYPOTHESIS: the wide standard stream objects, built uninitialized and set up later by _Winit.
// FUNCTION: STARFLEETOP 0x0074d757
// FUNCTION: STARFLEETOP 0x0074d74a
std::wfilebuf g_00c80650 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d784
// FUNCTION: STARFLEETOP 0x0074d777
std::wfilebuf g_00c805f8 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d7b1
// FUNCTION: STARFLEETOP 0x0074d7a4
std::wfilebuf g_00c806e0 = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d7e0
// FUNCTION: STARFLEETOP 0x0074d7d1
std::wistream std::wcin = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d824
// FUNCTION: STARFLEETOP 0x0074d815
std::wostream std::wcout = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d868
// FUNCTION: STARFLEETOP 0x0074d859
std::wostream std::wcerr = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d897
// FUNCTION: STARFLEETOP 0x0074d888
std::wostream std::wclog = std::_Noinit;

// FUNCTION: STARFLEETOP 0x0074d8ad
std::_Winit::_Winit()
{
	bool first;
	{
		std::_Lockit lock;
		if ( _Init_cnt >= 0 )
		{
			++_Init_cnt;
			first = false;
		}
		else
		{
			_Init_cnt = 1;
			first = true;
		}
	}
	if ( first )
	{
		new ( &g_00c80650 ) std::wfilebuf( stdin );
		new ( &g_00c805f8 ) std::wfilebuf( stdout );
		new ( &g_00c806e0 ) std::wfilebuf( stderr );
		new ( &std::wcin ) std::wistream( &g_00c80650, true );
		new ( &std::wcout ) std::wostream( &g_00c805f8, true );
		std::wcin.tie( &std::wcout );
		new ( &std::wcerr ) std::wostream( &g_00c806e0, true );
		std::wcerr.tie( &std::wcout );
		std::wcerr.setf( std::ios_base::unitbuf );
		new ( &std::wclog ) std::wostream( &g_00c806e0, true );
		std::wclog.tie( &std::wcout );
	}
}

// FUNCTION: STARFLEETOP 0x0074da2e
std::_Winit::~_Winit()
{
	bool last;
	{
		std::_Lockit lock;
		last = --_Init_cnt == 0;
	}
	if ( last )
	{
		// MATCH-ONLY: flush (0x0074db3a) is one body for the two kinds of stream; the evidence has it as
		// the narrow one's, which std::ios_base::Init's destructor uses.
		( (std::ostream&)std::wcout ).flush();
		( (std::ostream&)std::wcerr ).flush();
		( (std::ostream&)std::wclog ).flush();
	}
}

// FUNCTION: STARFLEETOP 0x0074da71
template<> std::basic_ostream<wchar_t, std::char_traits<wchar_t> >::basic_ostream(
	std::wstreambuf* buffer, bool standard, bool initialize )
{
	if ( initialize )
		init( buffer, standard );
}

// FUNCTION: STARFLEETOP 0x0074dadb
template<> std::basic_ostream<wchar_t, std::char_traits<wchar_t> >::basic_ostream(
	std::_Uninitialized )
{
	_Addstd();
}

// MATCH-ONLY: VC6 omits the unused constructor at 0x0074dadb.
// This call makes VC6 emit it out of line.
void fn_emit_0074dadb( void* storage, std::_Uninitialized selector )
{
	new ( storage ) std::wostream( selector );
}

// One body for the two kinds of stream, under the narrow one's name: 0x0074da2e calls it on wcout,
// wcerr and wclog.
// FUNCTION: STARFLEETOP 0x0074db3a
template<> std::ostream& std::ostream::flush()
{
	ios_base::iostate state = ios_base::goodbit;
	if( !fail() && rdbuf()->pubsync() == -1 )
		state |= ios_base::badbit;
	setstate( state );
	return *this;
}

// FUNCTION: STARFLEETOP 0x0074db8f
std::wistream::wistream( std::wstreambuf* buffer, bool standard )
	: _Chcount( 0 )
{
	init( buffer, standard );
}

// FUNCTION: STARFLEETOP 0x0074dbf7
std::wistream::wistream( std::_Uninitialized )
{
	_Addstd();
}

// MATCH-ONLY: VC6 omits the unused constructor at 0x0074dbf7.
// This call makes VC6 emit it out of line.
void fn_emit_0074dbf7( void* storage, std::_Uninitialized selector )
{
	new ( storage ) std::wistream( selector );
}

// FUNCTION: STARFLEETOP 0x0074de53
template<> std::wfilebuf::~wfilebuf()
{
	if( _Closef )
		close();
	delete _Str;
}

#include "unsorted/fn_0074e4c4_init.h"
