//	fn_006f7fa0_sort.h: the library's _Sort (<algorithm>) for strings in descending order.
//	MATCH-ONLY: declared as a specialization, so that tSettings::CreateProfileList (0x006f6d90) calls
//	it and only unsorted/fn_006F7000.cpp emits it.

#if !defined( fn_006f7fa0_sort_h )
#define fn_006f7fa0_sort_h

#pragma once

#include <string>
#include <functional>
#include <algorithm>

namespace std
{
template<> void _Sort( string* _F, string* _L, greater< string > _P, string* );	// 0x006f7fa0
}

#endif
