//	fn_00402bb6_Streambuf.h: the library stream buffer's sgetc (0x00402cc1) and snextc (0x00402cdf),
//	which unsorted/fn_00402000.cpp holds.
#ifndef fn_00402bb6_Streambuf_h
#define fn_00402bb6_Streambuf_h 1

#include <streambuf>

// MATCH-ONLY: declared, so that a unit calls the game's copies and emits none of its own; units built
// for speed would emit longer ones.
template<> std::streambuf::int_type std::streambuf::sgetc();
template<> std::streambuf::int_type std::streambuf::snextc();

#endif // fn_00402bb6_Streambuf_h
