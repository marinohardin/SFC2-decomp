// Unit:      unsorted/fn_0041A000.cpp
// Functions: 0x0041a061 to 0x0041af9d, 32 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <fstream>

// std::ostream::operator<<(long), out of line, as the library header writes it: the call goes
// through num_put's vtable +0x14, do_put for long. The analysis lists the return path after the
// catch funclet as a function of its own (0x0041a3bc), so the rebuilt tail scores as extra.
// MATCH-ONLY: written as a specialization with the header's body, since the copy the header
// instantiates carries no line of this unit.
// FUNCTION: STARFLEETOP 0x0041a2f0
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(long _X)
{
    iostate _St = goodbit;
    const sentry _Ok(*this);
    if (_Ok)
        {const _Nput& _Fac = std::use_facet(getloc(), (_Nput *)0, true);
        _TRY_IO_BEGIN
        if (_Fac.put(_Iter(rdbuf()), *this, fill(), _X).failed())
            _St |= badbit;
        _CATCH_IO_END}
    setstate(_St);
    return (*this);
}

// MATCH-ONLY: never called; it makes VC6 emit 0x0041a2f0, which nothing else in this unit
// calls out of line.
std::ostream& (std::ostream::*g_fn_0041a2f0)(long) = &std::ostream::operator<<;

// FUNCTION: STARFLEETOP 0x0041a581
std::ofstream::~ofstream()
{
}

// HYPOTHESIS: a caller in the original constructs a std::ofstream and so uses this instantiation.
template class std::basic_ofstream<char, std::char_traits<char> >;
