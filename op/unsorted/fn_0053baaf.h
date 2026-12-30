//	fn_0053baaf.h: std::ostream::operator<<(float), claimed in fn_0053B000.cpp (0x0053baaf).

#ifndef fn_0053baaf_h
#define fn_0053baaf_h 1

#include <ostream>
#include "unsorted/fn_00402b73_Src.h"

// The library's use_facet for num_put<char>, by the name it is claimed under (0x0041a7d6).
template<class _Facet> const _Facet& fn_0041a7d6(const std::locale& _L, const _Facet*, bool _Cfacet);

// MATCH-ONLY: the same body as the claimed one, which calls getloc and use_facet by the names they
// are claimed under. A unit that streams a float writes a copy of it even where the member is only
// declared as a specialization, and every copy has to name the same callees.
template<> inline std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(float _X)
{
	iostate _St = goodbit;
	const sentry _Ok(*this);
	if (_Ok)
		{const _Nput& _Fac = fn_0041a7d6(((const fn_00402b73_Src *)((const char *)this + (*(const int **)this)[1]))->fn_00402b73(), (_Nput *)0, true);
		_TRY_IO_BEGIN
		if (_Fac.put(_Iter(rdbuf()), *this, fill(), (double)_X).failed())
			_St |= badbit;
		_CATCH_IO_END}
	setstate(_St);
	return (*this);
}

#endif	// fn_0053baaf_h
