//	fn_0053baaf.h: declares std::ostream::operator<<(float) (0x0053baaf), defined in fn_0053B000.cpp.

#ifndef fn_0053baaf_h
#define fn_0053baaf_h 1

#include <ostream>

// MATCH-ONLY: a unit that streams a float includes this before it does, so that it calls the one
// definition instead of making its own copy.
template<> std::basic_ostream<char, std::char_traits<char> >& std::basic_ostream<char, std::char_traits<char> >::operator<<(float _X);

#endif	// fn_0053baaf_h
