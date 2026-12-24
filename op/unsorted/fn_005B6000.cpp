#include "Common/GenericFile.h"
#include <istream>

// FUNCTION: STARFLEETOP 0x005b6050
std::string tGFItem::GetName()
{
	return field_0004;
}

// FUNCTION: STARFLEETOP 0x005b61ed
template<> std::istream& std::istream::seekg( std::istream::pos_type _P )
{
	if( !fail() )
		rdbuf()->pubseekpos( _P, std::ios_base::in );
	return (*this);
}

// MATCH-ONLY: never called; they make VC6 emit the two members here, which nothing else in this
// unit uses. HYPOTHESIS: callers in the original used them so.
std::istream& (std::istream::*g_fn_005b61ed)( std::istream::pos_type ) = &std::istream::seekg;
std::istream::pos_type (std::istream::*g_fn_005b6229)() = &std::istream::tellg;

// FUNCTION: STARFLEETOP 0x005b6229
template<> std::istream::pos_type std::istream::tellg()
{
	if( !fail() )
		return (rdbuf()->pubseekoff( 0, std::ios_base::cur, std::ios_base::in ));
	else
		return (pos_type( -1 ));
}
