// Unit:      unsorted/fn_00405000.cpp
// Functions: 0x0040503b to 0x00405fdf, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <locale>
#include <errno.h>

#include "unsorted/fn_004055d4_do_get.h"

// The do_get overloads (0x004055d4, 0x0040567e, 0x00405728) are in unsorted/fn_004055d4_do_get.h; empty lines keep the line numbers.




















































// MATCH-ONLY: never called; the vftable it needs makes VC6 emit the do_get overloads above out of
// line. HYPOTHESIS: in the original use_facet's new num_get did so.
std::locale::facet* fn_004055d4_Emit()
{
    return new std::num_get<char, fn_004055d4_Iter>;
}

#include <string.h>
#include <string>
#include "unsorted/fn_004067db_String.h"
#include "unsorted/fn_00403ff1_Streambuf.h"

// HYPOTHESIS: true when the string equals the text, through the library's compare. The bytes
// are the original's; only the callee's name differs: the exe address is known as
// std::string::compare, and 0x004067db is claimed on a stand-in class.
// FUNCTION: STARFLEETOP 0x0040503b
char fn_0040503b(const std::string& param_1, char* param_2)
{
    return ((const fn_004067db_String*)&param_1)->compare(param_2) == 0;
}

// FUNCTION: STARFLEETOP 0x00405f77
template<> std::string& std::string::assign(size_type _N, char _C)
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

// MATCH-ONLY: the body calls the claimed copy of sbumpc (0x00403ff1) through its stand-in class.
// FUNCTION: STARFLEETOP 0x00405fbd
template<> void std::istreambuf_iterator<char, std::char_traits<char> >::_Inc()
{
    if (_Sbuf == 0 || std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(),
        ((fn_00403ff1_Streambuf*)_Sbuf)->fn_00403ff1()))
        _Sbuf = 0, _Got = true;
    else
        _Got = false;
}
