// MATCH-ONLY: the library's exception classes as unsorted/fn_005E9000.cpp needs them (0x005e9627
// throws one). The classes are in unsorted/logic_error.h; the members this unit emits are here,
// with the bodies the library's <stdexcept> gives them.
#ifndef FN_005E9000_STDEXCEPT_H
#define FN_005E9000_STDEXCEPT_H

// MATCH-ONLY: throw(), to keep the compiler from setting up an exception frame, as the original has
// none.
#define LOGIC_ERROR_DESTRUCTOR_THROW throw()
#include "unsorted/logic_error.h"

inline std::logic_error::~logic_error() throw() {}

// The body is ~logic_error's, expanded here; the deleting destructor of out_of_range calls it.
// FUNCTION: STARFLEETOP 0x005e96ba
// FUNCTION: STARFLEETOP 0x005e9681
inline std::out_of_range::~out_of_range() throw()
{
}

inline const char* std::logic_error::what() const { return _Str.c_str(); }
inline void std::logic_error::_Doraise() const { _RAISE( *this ); }

inline std::length_error::~length_error() {}
inline void std::length_error::_Doraise() const { _RAISE( *this ); }

#endif
