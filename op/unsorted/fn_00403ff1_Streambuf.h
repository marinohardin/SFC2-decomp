//	fn_00403ff1_Streambuf.h: shared by the units that call the library's streambuf::sbumpc (0x00403ff1).
#ifndef fn_00403ff1_Streambuf_h
#define fn_00403ff1_Streambuf_h 1

#include <streambuf>

// MATCH-ONLY: declared as a specialization, so that a unit which includes this calls the function and
// does not expand the library header's copy. Defined in fn_00403000.cpp.
template<> std::streambuf::int_type std::streambuf::sbumpc();




#endif // fn_00403ff1_Streambuf_h
