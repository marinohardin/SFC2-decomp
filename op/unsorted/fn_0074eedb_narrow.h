//	fn_0074eedb_narrow.h: the wide ctype's two do_narrow.
// Evidence:  library (STL); the units fn_0074E544.cpp to fn_00753000.cpp each emit them

#ifndef fn_0074eedb_narrow_h
#define fn_0074eedb_narrow_h 1

#include <locale>

int fn_0074d2ae(unsigned short value);

// MATCH-ONLY: the bodies are here, inline, for the reason fn_00750292_time_get.h gives; the library's
// call wctob by a name that is not the one 0x0074d2ae is claimed under.

// FUNCTION: STARFLEETOP 0x0074eedb
template<> inline char std::ctype<unsigned short>::do_narrow(unsigned short value, char) const
{
	return (char)fn_0074d2ae(value);
}

// FUNCTION: STARFLEETOP 0x0074eee8
template<> inline const unsigned short* std::ctype<unsigned short>::do_narrow( const unsigned short* first, const unsigned short* last, char, char* dest ) const
{
	for( ; first != last; ++first, ++dest )
		*dest = (char)fn_0074d2ae( *first );
	return first;
}

#endif	// fn_0074eedb_narrow_h
