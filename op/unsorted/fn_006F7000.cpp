// Unit:      unsorted/fn_006F7000.cpp
// Functions: 0x006f7ed0 to 0x006f7fa0, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY	// MATCH-ONLY: the copy constructor of basic_string is called, never emitted here
#include <ios>
#include <streambuf>
#include "unsorted/fn_006f7fa0_sort.h"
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

// The library's _Sort (<algorithm>) for strings in descending order, and the helpers it calls.
// MATCH-ONLY: written as a specialization so its body sits in this unit.
namespace std
{
template<> string _Median( string _X, string _Y, string _Z, greater< string > _P );	// 0x006f8410
template<> string* _Unguarded_partition( string* _F, string* _L, string _Piv, greater< string > _P );	// 0x006f85f0

// FUNCTION: STARFLEETOP 0x006f7fa0
template<> void _Sort( string* _F, string* _L, greater< string > _P, string* )
{
	for (; _SORT_MAX < _L - _F; )
		{string* _M = _Unguarded_partition(_F, _L, _Median(string(*_F),
			string(*(_F + (_L - _F) / 2)), string(*(_L - 1)), _P), _P);
		if (_L - _M <= _M - _F)
			_Sort(_M, _L, _P, (string*)0), _L = _M;
		else
			_Sort(_F, _M, _P, (string*)0), _F = _M; }
}
}
