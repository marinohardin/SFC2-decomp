//	fn_00405f77_assign.h: two library members the units beside unsorted/fn_00405000.cpp call.
// Evidence:  0x00405f77 and 0x00405fbd, claimed in unsorted/fn_00405000.cpp.

#if !defined( fn_00405f77_assign_h )
#define fn_00405f77_assign_h

#include <locale>
#include <string>
#include "unsorted/fn_00403ff1_Streambuf.h"

// MATCH-ONLY: written as the unit that claims them writes them, so that the copies the including
// unit compiles equal the original's rather than the header's.
template<> inline std::string& std::string::assign(size_type _N, char _C)
{
    if (_N == npos)
        std::_Xlen();
    if (_Grow(_N, true))
    {
        std::char_traits<char>::assign(_Ptr, _N, _C);
        _Eos(_N);
    }
    return (*this);
}

template<> inline void std::istreambuf_iterator<char, std::char_traits<char> >::_Inc()
{
    if (_Sbuf == 0 || std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(),
        ((fn_00403ff1_Streambuf*)_Sbuf)->fn_00403ff1()))
        _Sbuf = 0, _Got = true;
    else
        _Got = false;
}

#endif
