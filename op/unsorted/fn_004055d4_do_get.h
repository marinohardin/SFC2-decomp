//	fn_004055d4_do_get.h: std::num_get<char>'s do_get for bool, the integer, the floating and the pointer types.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004055d4_do_get_h
#define fn_004055d4_do_get_h 1

#include <locale>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string>
#include "unsorted/fn_00402b73_Src.h"
#include "unsorted/fn_00406540_Iter.h"

// MATCH-ONLY: the library's getloc by the name 0x00402b73 is claimed under.
#define fn_004055d4_getloc(_X) (((const fn_00402b73_Src&)(_X)).fn_00402b73())

typedef std::istreambuf_iterator<char, std::char_traits<char> > fn_004055d4_Iter;

// The library's use_facet for numpunct<char> and its _Getloctxt, by the names they are claimed under
// in fn_00406000.cpp.
const std::numpunct<char>& fn_004060d8(const std::locale& _L, const std::numpunct<char>*, bool _Cfacet);
int fn_0040619c(fn_004055d4_Iter& _F, fn_004055d4_Iter& _L, size_t _N, const char* _S);

// std::num_get<char>::do_get(bool&), out of line, as the library header writes it.
// FUNCTION: STARFLEETOP 0x0040513a
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, bool& _V) const
{
    int _Ans = -1;
    if (_X.flags() & std::ios_base::boolalpha)
    {
        const std::numpunct<char>& _Fac = fn_004060d8(fn_004055d4_getloc(_X), 0, true);
        std::string _Str(1, (char)0);
        _Str += _Fac.falsename();
        _Str += (char)0;
        _Str += _Fac.truename();
        _Ans = fn_0040619c(_F, _L, (size_t)2, _Str.c_str());
    }
    else
    {
        char _Ac[32], *_Ep;
        errno = 0;
        const unsigned long _Ulo = strtoul(_Ac, &_Ep, _Getifld(_Ac, _F, _L, _X.flags(), fn_004055d4_getloc(_X)));
        if (_Ep != _Ac && errno == 0 && _Ulo <= 1)
            _Ans = _Ulo;
    }
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ans < 0)
        _St |= std::ios_base::failbit;
    else
        _V = _Ans != 0;
    return (_F);
}

// std::num_get<char>::do_get(unsigned short&), likewise.
// FUNCTION: STARFLEETOP 0x004052e4
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, unsigned short& _V) const
{
    char _Ac[32], *_Ep;
    errno = 0;
    int _Base = _Getifld(_Ac, _F, _L, _X.flags(), fn_004055d4_getloc(_X));
    char* _S = _Ac[0] == '-' ? _Ac + 1 : _Ac;
    const unsigned long _Ans = strtoul(_S, &_Ep, _Base);
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _S || errno != 0 || USHRT_MAX < _Ans)
        _St |= std::ios_base::failbit;
    else
        _V = (unsigned short)(_Ac[0] == '-' ? 0 - _Ans : _Ans);
    return (_F);
}

// std::num_get<char>::do_get(unsigned int&), likewise.
// FUNCTION: STARFLEETOP 0x004053b0
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, unsigned int& _V) const
{
    char _Ac[32], *_Ep;
    errno = 0;
    int _Base = _Getifld(_Ac, _F, _L, _X.flags(), fn_004055d4_getloc(_X));
    char* _S = _Ac[0] == '-' ? _Ac + 1 : _Ac;
    const unsigned long _Ans = strtoul(_S, &_Ep, _Base);
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _S || errno != 0 || UINT_MAX < _Ans)
        _St |= std::ios_base::failbit;
    else
        _V = (unsigned int)(_Ac[0] == '-' ? 0 - _Ans : _Ans);
    return (_F);
}

// std::num_get<char>::do_get(long&), likewise.
// FUNCTION: STARFLEETOP 0x00405478
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, long& _V) const
{
    char _Ac[32], *_Ep;
    errno = 0;
    const long _Ans = strtol(_Ac, &_Ep, _Getifld(_Ac, _F, _L, _X.flags(), fn_004055d4_getloc(_X)));
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _Ac || errno != 0)
        _St |= std::ios_base::failbit;
    else
        _V = _Ans;
    return (_F);
}

// std::num_get<char>::do_get(unsigned long&), likewise.
// FUNCTION: STARFLEETOP 0x00405526
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, unsigned long& _V) const
{
    char _Ac[32], *_Ep;
    errno = 0;
    const unsigned long _Ans = strtoul(_Ac, &_Ep, _Getifld(_Ac, _F, _L, _X.flags(), fn_004055d4_getloc(_X)));
    if (_F == _L)
        _St |= std::ios_base::eofbit;
    if (_Ep == _Ac || errno != 0)
        _St |= std::ios_base::failbit;
    else
        _V = _Ans;
    return (_F);
}

// std::num_get<char>::do_get(float&), likewise.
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

// MATCH-ONLY: the library iterator's operator*, calling _Peek (0x00405fdf) by the name equal uses.
inline char fn_004055d4_deref(const fn_004055d4_Iter& _F)
{
    if (!((const fn_00406540_Iter&)_F)._Got)
        ((fn_00406540_Iter*)&_F)->fn_00405fdf();
    return ((const fn_00406540_Iter&)_F)._Val;
}

// std::num_get<char>::do_get(void*&), likewise.
// FUNCTION: STARFLEETOP 0x004057d2
template<> inline fn_004055d4_Iter std::num_get<char, fn_004055d4_Iter>::do_get(fn_004055d4_Iter _F, fn_004055d4_Iter _L, std::ios_base& _X, std::ios_base::iostate& _St, void*& _V) const
{
    const int _NL = 1 + (sizeof (void*) - 1) / sizeof (unsigned long);
    char _Ac[32], *_Ep;
    union
    {
        void* _Pv;
        unsigned long _Uln[_NL];
    } _U;
    for (int _I = 0; ; ++_F)
    {
        errno = 0;
        _U._Uln[_I] = strtoul(_Ac, &_Ep, _Getifld(_Ac, _F, _L, std::ios_base::hex, fn_004055d4_getloc(_X)));
        if (_F == _L)
            _St |= std::ios_base::eofbit;
        if (_Ep == _Ac || errno != 0)
        {
            _St |= std::ios_base::failbit;
            break;
        }
        if (_NL <= ++_I)
            break;
        if (_F == _L || fn_004055d4_deref(_F) != ':')
        {
            _St |= std::ios_base::failbit;
            break;
        }
    }
    if (!(_St & std::ios_base::failbit))
        _V = _U._Pv;
    return (_F);
}

// Defined in fn_00405000.cpp (0x0040505e); declared here so that no other unit instantiates it.
namespace std
{
template<> const std::num_get<char, fn_004055d4_Iter>& use_facet(const std::locale& _L, const std::num_get<char, fn_004055d4_Iter>*, bool _Cfacet);
}

#endif // fn_004055d4_do_get_h
