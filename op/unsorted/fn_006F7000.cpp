// Unit:      unsorted/fn_006F7000.cpp
// Functions: 0x006f7ed0 to 0x006f7fa0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <ios>
#include <streambuf>

extern "C" int atexit(void (*func)(void));

// MATCH-ONLY: written as specializations so their bodies sit in this unit; inline, as the
// library's members are.
namespace std
{
// FUNCTION: STARFLEETOP 0x006f7ed0
template<> inline void basic_ios< char, char_traits< char > >::setstate( ios_base::iostate _St, bool _Ex )
{
	if( _St != ios_base::goodbit )
	{
		clear( (ios_base::iostate)( (int)rdstate() | (int)_St ), _Ex );
	}
}

// FUNCTION: STARFLEETOP 0x006f7f10
template<> inline void basic_streambuf< char, char_traits< char > >::setg( char* _B, char* _N, char* _L )
{
	*_IGbeg = _B, *_IGnext = _N, *_IGcnt = _L - _N;
}

// FUNCTION: STARFLEETOP 0x006f7f30
template<> inline void basic_streambuf< char, char_traits< char > >::setp( char* _B, char* _L )
{
	*_IPbeg = _B, *_IPnext = _B, *_IPcnt = _L - _B;
}
}

// MATCH-ONLY: never called; makes VC6 emit the three members above. The class reaches the
// protected ones.
class fn_006f7ed0_emit : public std::streambuf
{
public:
	static void fn_emit_006f7ed0( std::ios* stream, fn_006f7ed0_emit* buffer );
};

void fn_006f7ed0_emit::fn_emit_006f7ed0( std::ios* stream, fn_006f7ed0_emit* buffer )
{
	void (std::ios::*setState)( std::ios_base::iostate, bool ) = &std::ios::setstate;
	void (std::streambuf::*setGet)( char*, char*, char* ) = &fn_006f7ed0_emit::setg;
	void (std::streambuf::*setPut)( char*, char* ) = &fn_006f7ed0_emit::setp;

	( stream->*setState )( 0, false );
	( buffer->*setGet )( 0, 0, 0 );
	( buffer->*setPut )( 0, 0 );
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006f7f80
void fn_006f7f80()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006f7f90
void fn_006f7f90()
{
	atexit(fn_004bd431);
}
