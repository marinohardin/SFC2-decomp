//	fn_00404ece_Streambuf.h
//
//	MATCH-ONLY: the library's <streambuf> with basic_streambuf::sputc declared only. The game kept one
//	copy of it, built for size (0x00404ece, in fn_00404000.cpp). A unit built for speed that calls it
//	would emit a larger copy under the same name: the compiler takes the library's in-class body even
//	where the member is declared as a specialization. So the body goes to a second member, which
//	nothing calls. Include it before any other header that brings in <streambuf>.
#if !defined( fn_00404ece_Streambuf_h )
#define fn_00404ece_Streambuf_h

#if defined( _STREAMBUF_ )
#error include fn_00404ece_Streambuf.h before <streambuf>
#endif

#include <xlocnum>
#define sputc( parameter )	sputc( parameter ); int_type fn_sputc_unused( parameter )
#include <streambuf>
#undef sputc

// MATCH-ONLY: declared only, for the same reason: the units call the game's copy of the text writer
// (0x00461164, in fn_00461000.cpp).
#include <ostream>
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }

#endif
