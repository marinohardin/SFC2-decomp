//	fn_004055d4_do_get.h: std::num_get<char>'s do_get for the floating types.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004055d4_do_get_h
#define fn_004055d4_do_get_h 1

#include <locale>
#include <errno.h>
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_00406540_Iter.h"

// MATCH-ONLY: the library's getloc by the name 0x00402b73 is claimed under.
#define fn_004055d4_getloc(_X) (((const fn_00402b73_Src&)(_X)).fn_00402b73())

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_004055d4_Iter;

// std::num_get<char>::do_get(float&), out of line, as the library header writes it.
// FUNCTION: STARFLEETOP 0x004055d4
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, float& _V) const
{
    char _Ac[76], *_Ep;
    errno = 0;
    float _Ans = _Stof(_Ac, &_Ep, _Getffld(_Ac, _F, _L, fn_004055d4_getloc(_X)));
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _Ac || errno != 0)
        _St |= std::ios_base::failbit;
    else
        _V = _Ans;
    return (_F);
}

// std::num_get<char>::do_get(double&), likewise.
// FUNCTION: STARFLEETOP 0x0040567e
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, double& _V) const
{
    char _Ac[76], *_Ep;
    errno = 0;
    double _Ans = _Stod(_Ac, &_Ep, _Getffld(_Ac, _F, _L, fn_004055d4_getloc(_X)));
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _Ac || errno != 0)
        _St |= std::ios_base::failbit;
    else
        _V = _Ans;
    return (_F);
}

// std::num_get<char>::do_get(long double&), likewise.
// FUNCTION: STARFLEETOP 0x00405728
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, long double& _V) const
{
    char _Ac[76], *_Ep;
    errno = 0;
    long double _Ans = _Stold(_Ac, &_Ep, _Getffld(_Ac, _F, _L, fn_004055d4_getloc(_X)));
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _Ac || errno != 0)
        _St |= std::ios_base::failbit;
    else
        _V = _Ans;
    return (_F);
}

// Defined in fn_00405000.cpp (0x0040505e); declared here so that no other unit instantiates it.
namespace std
{
template<> const std::num_get<char, fn_004055d4_Iter>& use_facet(const std::locale& _L, const std::num_get<char, fn_004055d4_Iter>*, bool _Cfacet);
}

#endif // fn_004055d4_do_get_h
