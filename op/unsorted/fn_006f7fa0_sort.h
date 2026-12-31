//	fn_006f7fa0_sort.h: the library's sort helpers (<algorithm>) for strings in descending order.
//	MATCH-ONLY: declared as specializations, so that tSettings::CreateProfileList (0x006f6d90) calls
//	them and only unsorted/fn_006F7000.cpp and unsorted/fn_006F8000.cpp emit them.

#if !defined( fn_006f7fa0_sort_h )
#define fn_006f7fa0_sort_h

#pragma once

#include <string>
#include <functional>
#include <algorithm>

namespace std
{
template<> void _Sort( string* _F, string* _L, greater< string > _P, string* );	// 0x006f7fa0
template<> void _Unguarded_insert( string* _L, string _V, greater< string > _P );	// 0x006f80b0
template<> void _Insertion_sort_1( string* _F, string* _L, greater< string > _P, string* );	// 0x006f8220
}

#endif
