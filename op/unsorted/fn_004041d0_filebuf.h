//	fn_004041d0_filebuf.h: the library's filebuf constructor (0x004041d0).
// Evidence:  calls (declared here because two units use it)

#ifndef fn_004041d0_filebuf_h
#define fn_004041d0_filebuf_h 1

#include <fstream>
#include "unsorted/fn_00404184_Locale.h"

// MATCH-ONLY: builds a locale with the game's copy of the locale's constructor (0x00404184), under
// the name it is claimed by.
__forceinline std::_Uninitialized fn_00404184_build( std::locale* pLocale )
{
	( (fn_00404184_LocaleT<char> *)pLocale )->fn_00404184_LocaleT<char>::fn_00404184_LocaleT();
	return std::_Noinit;
}

#include "unsorted/fn_0040499a_Obj.h"

// FUNCTION: STARFLEETOP 0x004041d0
template<> inline std::basic_filebuf< char, std::char_traits< char > >::basic_filebuf( FILE* _F )
	: _Loc( fn_00404184_build( &_Loc ) )
{
	( (fn_0040499a_Obj *)this )->fn_0040499a( (char **)_F, _Newfl );
}

#endif	// fn_004041d0_filebuf_h
