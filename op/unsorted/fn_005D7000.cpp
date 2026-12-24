// Unit:      unsorted/fn_005D7000.cpp
// Functions: 0x005d700c to 0x005d70c1, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <algorithm>
#include <xstring>

#include "unsorted/fn_005d70c1_element.h"















template<> int std::wstring::compare(size_type, size_type, const wchar_t*, size_type) const;

// MATCH-ONLY: never used; it makes VC6 emit 0x005d700c, which is inline and otherwise unused here.
int (std::wstring::*g_fn_005d700c)(std::wstring::size_type, std::wstring::size_type, const wchar_t*, std::wstring::size_type) const = &std::wstring::compare;

// The library's wide string compare, out of line, as string::compare is in fn_00406000.cpp.
// FUNCTION: STARFLEETOP 0x005d700c
template<> int std::wstring::compare(size_type _P0, size_type _N0, const wchar_t* _S, size_type _M) const
{
	if (_Len < _P0)
		_Xran();
	if (_Len - _P0 < _N0)
		_N0 = _Len - _P0;
	size_type _Ans = std::char_traits<wchar_t>::compare(_Psum(_Ptr, _P0), _S, _N0 < _M ? _N0 : _M);
	return (_Ans != 0 ? _Ans : _N0 < _M ? -1 : _N0 == _M ? 0 : +1);
}

#include "Common/Thread/Thread.h"

namespace WONAPI { enum WONStatus {}; }

// MATCH-ONLY: the constructor is written as an explicit specialization, so that the claim has a
// definition of its own in this unit, as for 0x007226d0.
// FUNCTION: STARFLEETOP 0x005d70a1
template<>
inline tInterlockedType< WONAPI::WONStatus >::tInterlockedType( const WONAPI::WONStatus& value )
{
	fValue = value;
}

template class tInterlockedType< WONAPI::WONStatus >;

namespace std
{
template<> void _Insertion_sort_1( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
template<> void _Sort( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* );
template<> void _Unguarded_insert( fn_005d70c1_element* _L, fn_005d70c1_element _V, fn_005d70c1_predicate _P );

// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x005d70c1
template<> void _Sort_0( fn_005d70c1_element* _F, fn_005d70c1_element* _L, fn_005d70c1_predicate _P, fn_005d70c1_element* )
{
	if (_L - _F <= _SORT_MAX)
		_Insertion_sort(_F, _L, _P);
	else
	{
		_Sort(_F, _L, _P, (fn_005d70c1_element*)0);
		_Insertion_sort(_F, _F + _SORT_MAX, _P);
		for (fn_005d70c1_element* _M = _F + _SORT_MAX; _M != _L; ++_M)
			_Unguarded_insert(_M, fn_005d70c1_element(*_M), _P);
	}
}
}
