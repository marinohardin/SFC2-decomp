//	fn_0041a7d6_use_facet.h: the library's use_facet for num_put<char>, claimed at 0x0041a7d6.
// Evidence:  calls (the library's own function; the body is in fn_0041A000.cpp)

#ifndef fn_0041a7d6_use_facet_h
#define fn_0041a7d6_use_facet_h 1

#include <locale>
#include "unsorted/fn_00402b73_Src.h"

// MATCH-ONLY: declared as a specialization, so that a unit which includes this calls the claimed
// function and does not instantiate the library header's copy. fn_0041A000.cpp declares it inline
// instead of including this file.
namespace std
{
template<> const num_put<char, ostreambuf_iterator<char, char_traits<char> > >& use_facet(const locale& _L, const num_put<char, ostreambuf_iterator<char, char_traits<char> > >*, bool _Cfacet);
}
// The function by the name it is claimed under.
template<class _Facet> const _Facet& fn_0041a7d6(const std::locale& _L, const _Facet*, bool _Cfacet);

#endif	// fn_0041a7d6_use_facet_h
