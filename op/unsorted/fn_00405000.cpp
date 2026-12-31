// Unit:      unsorted/fn_00405000.cpp
// Functions: 0x0040503b to 0x00405fdf, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <locale>
#include <errno.h>
template<> char std::istreambuf_iterator<char, std::char_traits<char> >::_Peek();	// 0x00405fdf

#include "unsorted/fn_004055d4_do_get.h"
#include "unsorted/fn_00402bb6_Streambuf.h"

// The do_get overloads (0x004055d4, 0x0040567e, 0x00405728) are in unsorted/fn_004055d4_do_get.h; empty lines keep the line numbers.



















































#include <string.h>
#include <string>
#include "unsorted/fn_004067db_String.h"
#include "unsorted/fn_00403ff1_Streambuf.h"
#include "unsorted/fn_00402b90_Obj.h"

fn_00402b90_Obj* fn_004066f1(fn_00402b90_Obj* p);

// HYPOTHESIS: true when the string equals the text, through the library's compare. The bytes
// are the original's; only the callee's name differs: the exe address is known as
// std::string::compare, and 0x004067db is claimed on a stand-in class.
// FUNCTION: STARFLEETOP 0x0040503b
char fn_0040503b(const std::string& param_1, char* param_2)
{
    return ((const fn_004067db_String*)&param_1)->compare(param_2) == 0;
}

// The library's use_facet for num_get<char>, as the header writes it. Its new num_get makes VC6
// emit the do_get overloads above.
// MATCH-ONLY: a specialization, so that the call names the library's _Save as 0x004066f1 is claimed.
namespace std
{
// FUNCTION: STARFLEETOP 0x0040505e
template<> const std::num_get<char, fn_004055d4_Iter>& use_facet(const std::locale& _L, const std::num_get<char, fn_004055d4_Iter>*, bool _Cfacet)
{
    static const std::locale::facet* _Psave = 0;
    std::_Lockit _Lk;
    size_t _Id = std::num_get<char, fn_004055d4_Iter>::id;
    const std::locale::facet* _Pf = _L._Getfacet(_Id, true);
    if (_Pf != 0)
        ;
    else if (!_Cfacet || !_L._Iscloc())
        throw std::bad_cast("missing locale facet");
    else if (_Psave != 0)
        _Pf = _Psave;
    else
        _Pf = _Psave = (const std::locale::facet*)fn_004066f1((fn_00402b90_Obj*)new std::num_get<char, fn_004055d4_Iter>);
    return *(const std::num_get<char, fn_004055d4_Iter>*)_Pf;
}
}

// The library's own falsename and truename, as its header writes them.
// MATCH-ONLY: specializations, so that they have a line here to claim.
// FUNCTION: STARFLEETOP 0x00405f49
template<> std::string std::numpunct<char>::falsename() const
{
    return (do_falsename());
}

// FUNCTION: STARFLEETOP 0x00405f60
template<> std::string std::numpunct<char>::truename() const
{
    return (do_truename());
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

// The iterator's step, as the library header writes it.
// FUNCTION: STARFLEETOP 0x00405fbd
template<> void std::istreambuf_iterator<char, std::char_traits<char> >::_Inc()
{
    if (_Sbuf == 0 || std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(),
        _Sbuf->sbumpc()))
        _Sbuf = 0, _Got = true;
    else
        _Got = false;
}

// The library iterator's _Peek, as the library header writes it; sgetc is called by the name it is
// claimed under.
// FUNCTION: STARFLEETOP 0x00405fdf
template<> char std::istreambuf_iterator<char, std::char_traits<char> >::_Peek()
{
    int _C;
    if (_Sbuf == 0 || std::char_traits<char>::eq_int_type(std::char_traits<char>::eof(),
        _C = ((fn_00402bb6_Streambuf*)_Sbuf)->fn_00402cc1()))
        _Sbuf = 0;
    else
        _Val = std::char_traits<char>::to_char_type(_C);
    _Got = true;
    return (_Val);
}
