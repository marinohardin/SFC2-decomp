//	fn_004055d4_do_get.h: std::num_get<char>'s do_get for bool, the integer, the floating and the pointer types.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004055d4_do_get_h
#define fn_004055d4_do_get_h 1

#include <locale>
#include <errno.h>
#include <limits.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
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

// Defined in fn_00405000.cpp (0x00405f49, 0x00405f60).
template<> std::string std::numpunct<char>::falsename() const;
template<> std::string std::numpunct<char>::truename() const;

// Defined below (0x004058c8), after the do_get overloads that call it.
template<> inline int std::num_get<char, fn_004055d4_Iter>::_Getifld(char* _Ac, fn_004055d4_Iter& _F, fn_004055d4_Iter& _L, std::ios_base::fmtflags _Fl, const std::locale& _Loc);

// The library's isdigit for char, by the name it is claimed under in fn_00406000.cpp.
bool fn_00406487(char _C, const std::locale& _L);

// Defined below (0x00405c5d), likewise.
template<> inline int std::num_get<char, fn_004055d4_Iter>::_Getffld(char* _Ac, fn_004055d4_Iter& _F, fn_004055d4_Iter& _L, const std::locale& _Loc);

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

// MATCH-ONLY: the library's _Tidy (0x005da20a), specialized so that VC6 compiles it here. The original's
// compiler had compiled it before _Getifld, so it knew that _Tidy cannot throw and set no unwind state
// before the two string destructors of _Getifld.
template<> inline void std::string::_Tidy(bool _Built)
{
    if (!_Built || _Ptr == 0)
        ;
    else if (_Refcnt(_Ptr) == 0 || _Refcnt(_Ptr) == _FROZEN)
        allocator.deallocate(_Ptr - 1, _Res + 2);
    else
        --_Refcnt(_Ptr);
    _Ptr = 0, _Len = 0, _Res = 0;
}

// std::num_get<char>::_Getifld: collects an integer field as text and returns its base.
// FUNCTION: STARFLEETOP 0x004058c8
template<> inline int std::num_get<char, fn_004055d4_Iter>::_Getifld(char* _Ac, fn_004055d4_Iter& _F, fn_004055d4_Iter& _L, std::ios_base::fmtflags _Fl, const std::locale& _Loc)
{
    const std::numpunct<char>& _Fac = fn_004060d8(_Loc, 0, true);
    const std::string _Gr = _Fac.grouping();
    const char _Ks = _Fac.thousands_sep();
    char* _P = _Ac;
    if (_F == _L)
        ;
    else if (*_F == '+')
        *_P++ = '+', ++_F;
    else if (*_F == '-')
        *_P++ = '-', ++_F;
    std::ios_base::fmtflags _Bfl = _Fl & std::ios_base::basefield;
    int _Base = _Bfl == std::ios_base::oct ? 8
        : _Bfl == std::ios_base::hex ? 16
        : _Bfl == 0 ? 0 : 10;
    bool _Seendigit = false;
    bool _Nonzero = false;
    if (_F != _L && *_F == '0')
    {
        _Seendigit = true, ++_F;
        if (_F != _L && (*_F == 'x' || *_F == 'X')
            && (_Base == 0 || _Base == 16))
            _Base = 16, _Seendigit = false, ++_F;
        else if (_Base == 0)
            _Base = 8;
    }
    int _Dlen = _Base == 0 || _Base == 10 ? 10
        : _Base == 8 ? 8 : 16 + 6;
    std::string _Grs((size_t)1, (char)(_Seendigit != 0));
    size_t _Ng = 0;
    for (char* const _Pe = &_Ac[32 - 1]; _F != _L; ++_F)
        if (memchr("0123456789abcdefABCDEF", *_P = *_F, _Dlen) != 0)
        {
            if ((_Nonzero || *_P != '0') && _P < _Pe)
                ++_P, _Nonzero = true;
            _Seendigit = true;
            if (_Grs[_Ng] != CHAR_MAX)
                ++_Grs[_Ng];
        }
        else if (_Grs[_Ng] == '\0' || _Ks == (char)0 || *_F != _Ks)
            break;
        else
        {
            _Grs.append((std::string::size_type)1, '\0');
            ++_Ng;
        }
    if (_Ng == 0)
        ;
    else if ('\0' < _Grs[_Ng])
        ++_Ng;
    else
        _Seendigit = false;
    const char* _Pg = _Gr.c_str();
    for (; _Seendigit && 0 < _Ng; --_Ng)
        if (*_Pg == CHAR_MAX)
            break;
        else if (0 < --_Ng && *_Pg != _Grs[_Ng]
            || 0 == _Ng && *_Pg < _Grs[_Ng])
            _Seendigit = false;
        else if ('\0' < _Pg[1])
            ++_Pg;
    if (_Seendigit && !_Nonzero)
        *_P++ = '0';
    else if (!_Seendigit)
        _P = _Ac;
    *_P = '\0';
    return (_Base);
}

// std::num_get<char>::_Getffld: collects a floating field as text and returns its power of ten.
// FUNCTION: STARFLEETOP 0x00405c5d
template<> inline int std::num_get<char, fn_004055d4_Iter>::_Getffld(char* _Ac, fn_004055d4_Iter& _F, fn_004055d4_Iter& _L, const std::locale& _Loc)
{
    const std::numpunct<char>& _Fac = fn_004060d8(_Loc, 0, true);
    char* _P = _Ac;
    if (_F == _L)
        ;
    else if (*_F == '+')
        *_P++ = '+', ++_F;
    else if (*_F == '-')
        *_P++ = '-', ++_F;
    bool _Seendigit = false;
    for (; _F != _L && *_F == '0'; ++_F)
        _Seendigit = true;
    if (_Seendigit)
        *_P++ = '0';
    int _Ns = 0;
    int _Pten = 0;
    for (; _F != _L && fn_00406487(*_P = *_F, _Loc); _Seendigit = true, ++_F)
        if (_Ns < 36)
            ++_P, ++_Ns;
        else
            ++_Pten;
    if (_F != _L && *_F == _Fac.decimal_point())
        *_P++ = localeconv()->decimal_point[0], ++_F;
    if (_Ns == 0)
    {
        for (; _F != _L && *_F == '0'; ++_F)
            --_Pten, _Seendigit = true;
        if (_Pten < 0)
            *_P++ = '0', ++_Pten;
    }
    for (; _F != _L && fn_00406487(*_P = *_F, _Loc); _Seendigit = true, ++_F)
        if (_Ns < 36)
            ++_P, ++_Ns;
    if (_Seendigit && _F != _L && (*_F == 'e' || *_F == 'E'))
    {
        *_P++ = 'e', ++_F;
        _Seendigit = false, _Ns = 0;
        if (_F == _L)
            ;
        else if (*_F == '+')
            *_P++ = '+', ++_F;
        else if (*_F == '-')
            *_P++ = '-', ++_F;
        for (; _F != _L && *_F == '0'; ++_F)
            _Seendigit = true;
        if (_Seendigit)
            *_P++ = '0';
        for (; _F != _L && fn_00406487(*_P = *_F, _Loc); _Seendigit = true, ++_F)
            if (_Ns < 8)
                ++_P, ++_Ns;
    }
    if (!_Seendigit)
        _P = _Ac;
    *_P = '\0';
    return (_Pten);
}

// Defined in fn_00405000.cpp (0x0040505e); declared here so that no other unit instantiates it.
namespace std
{
template<> const std::num_get<char, fn_004055d4_Iter>& use_facet(const std::locale& _L, const std::num_get<char, fn_004055d4_Iter>*, bool _Cfacet);
}

#endif // fn_004055d4_do_get_h
