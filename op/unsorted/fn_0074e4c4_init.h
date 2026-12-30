//	fn_0074e4c4_init.h: the wide filebuf's initialiser.
// Evidence:  library (STL); the units fn_0074D6D4.cpp and fn_0074E000.cpp each emit it

#ifndef fn_0074e4c4_init_h
#define fn_0074e4c4_init_h 1

#include <fstream>
#include <new>
#include "unsorted/fn_00404184_Locale.h"
#include "unsorted/fn_00404b1c_Streambuf.h"

// MATCH-ONLY: inline, so that both units compile the claimed copy. Included at the end of a unit that
// constructs a filebuf: a constructor that sees the body would expand it.
// FUNCTION: STARFLEETOP 0x0074e4c4
template<> inline void std::wfilebuf::_Init( FILE* file, std::wfilebuf::_Initfl which )
{
	static mbstate_t state;
	_Closef = which == _Openfl;
	if( which == _Newfl )
	{
		_Loc.locale::~locale();
		new ( (fn_00404184_LocaleT<char>*)&_Loc ) fn_00404184_LocaleT<char>;
		_Str = 0;
	}
	( (fn_00404b1c_Streambuf*)this )->fn_00404b1c();
	_File = file;
	_State = state;
	_State0 = state;
	_Pcvt = 0;
}

#endif	// fn_0074e4c4_init_h
