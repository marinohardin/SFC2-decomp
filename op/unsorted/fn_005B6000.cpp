#include "unsorted/fn_00404b5e_ctype.h"
#include "Common/GenericFile.h"
#include <istream>
#include "unsorted/fn_00402bb6_Streambuf.h"

// FUNCTION: STARFLEETOP 0x005b6050
std::string tGFItem::GetName()
{
	return field_0004;
}

// std::istream::read, as the library header writes it.
// MATCH-ONLY: inline, the same kind of definition as the library's own copy, which
// Common/DataStore/DataStoreBuffer.cpp has to see and so emits as well.
// FUNCTION: STARFLEETOP 0x005b6086
template<> inline std::istream& std::istream::read( char* _S, std::streamsize _N )
{
	iostate _St = goodbit;
	_Chcount = 0;
	const sentry _Ok( *this, true );
	if( _Ok )
	{
		_TRY_IO_BEGIN
		const std::streamsize _M = rdbuf()->sgetn( _S, _N );
		_Chcount += _M;
		if( _M != _N )
			_St |= eofbit | failbit;
		_CATCH_IO_END
	}
	setstate( _St );
	return (*this);
}

// std::istream::peek, out of line, as the library header writes it.
// MATCH-ONLY: the streambuf's sgetc is called by the name it is claimed under (0x00402cc1).
// FUNCTION: STARFLEETOP 0x005b613a
template<> std::istream::int_type std::istream::peek()
{
	iostate _St = goodbit;
	_Chcount = 0;
	int_type _C;
	const sentry _Ok( *this, true );
	if( !_Ok )
		_C = std::char_traits<char>::eof();
	else
	{
		_TRY_IO_BEGIN
		if( std::char_traits<char>::eq_int_type( std::char_traits<char>::eof(),
			_C = ( (fn_00402bb6_Streambuf*)rdbuf() )->fn_00402cc1() ) )
			_St |= eofbit;
		_CATCH_IO_END
	}
	setstate( _St );
	return (_C);
}

// FUNCTION: STARFLEETOP 0x005b61ed
template<> std::istream& std::istream::seekg( std::istream::pos_type _P )
{
	if( !fail() )
		rdbuf()->pubseekpos( _P, std::ios_base::in );
	return (*this);
}

// MATCH-ONLY: never called; they make VC6 emit the four members here, which nothing else in this
// unit uses. HYPOTHESIS: callers in the original used them so.
std::istream& (std::istream::*g_fn_005b6086)( char*, std::streamsize ) = &std::istream::read;
std::istream::int_type (std::istream::*g_fn_005b613a)() = &std::istream::peek;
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
