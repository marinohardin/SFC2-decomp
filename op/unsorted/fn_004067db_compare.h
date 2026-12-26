//	fn_004067db_compare.h: the library's string compare against a character array.
// Evidence:  calls (0x0040651e, compare(const basic_string&), calls it as the library's header does)
// MATCH-ONLY: in a header of its own, for unsorted/fn_00406000.cpp alone: VC6's listing names the
// file of the body only when it is not the file of the function before it.

#ifndef fn_004067db_compare_h
#define fn_004067db_compare_h 1

#include <string>

// The library's compare(pos, n, const char*, n), as its header writes it; 0x0040651e calls it.
// FUNCTION: STARFLEETOP 0x004067db
template<> int std::string::compare(size_type _P0, size_type _N0, const char* _S, size_type _M) const
{
    if (_Len < _P0)
        std::_Xran();
    if (_Len - _P0 < _N0)
        _N0 = _Len - _P0;
    size_type _Ans = std::char_traits<char>::compare(_Psum(_Ptr, _P0), _S, _N0 < _M ? _N0 : _M);
    return (_Ans != 0 ? _Ans : _N0 < _M ? -1 : _N0 != _M);
}

#endif // fn_004067db_compare_h
