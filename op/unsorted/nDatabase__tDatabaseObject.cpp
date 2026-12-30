// Unit:      unsorted/nDatabase__tDatabaseObject.cpp
// Functions: 0x006fc1f0 to 0x006fc450, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x006fc200 calls the game's assign (0x00403b49)
#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: and its _Grow (0x00403dae)
#include <string>

// MATCH-ONLY: the library's insert restated as a specialization that calls _Eos (0x00619b70) through a
// member pointer: 0x006fc200 has that call, and by its name VC6 expands _Eos there.
template<> inline std::string& std::string::insert( size_type _P0, const char* _S, size_type _M )
{
	if ( _Len < _P0 )
		_Xran();
	if ( npos - _Len <= _M )
		_Xlen();
	size_type _N;
	if ( 0 < _M && _Grow( _N = _Len + _M ) )
	{
		std::char_traits<char>::move( _Ptr + _P0 + _M, _Ptr + _P0, _Len - _P0 );
		std::char_traits<char>::copy( _Ptr + _P0, _S, _M );
		void (std::string::*eos)( size_type ) = &std::string::_Eos;
		(this->*eos)( _N );
	}
	return ( *this );
}

#include "Common/Database/DatabaseObject.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_00403d05_String.h"
namespace std { template<> ostream& operator<<( ostream& _O, const char* _X ); }	// MATCH-ONLY: called (0x00461164), never emitted here
extern "C" int atexit(void (*func)(void));

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x006fc1f0
void tDatabaseObject::SQLFillUpdateStream( std::stringstream* SQL, bool lastOne )
{
}

// Doubles every quote in the text, for a string inside an SQL statement.
// FUNCTION: STARFLEETOP 0x006fc200
std::string tDatabaseObject::fn_006fc200( std::string text )
{
	std::string::size_type pos = 0;
	while( pos < text.size() )
	{
		pos = ( (const fn_00403d05_String*)&text )->fn_00403d05( "'", pos, strlen( "'" ) );
		if( pos == std::string::npos )
			break;
		text.insert( pos++, "'" );
		pos++;
	}
	return text;
}

// FUNCTION: STARFLEETOP 0x006fc370
const char* tDatabaseObject::SQLTableName() const
{
	nLog::error << "tDatabaseObject: There is no SQL Table Name for the base class" << nLog::report;
	throw;
}

// FUNCTION: STARFLEETOP 0x006fc3a0
const char* tDatabaseObject::SQLFieldNames() const
{
	nLog::error << "tDatabaseObject: There are no SQL Field Names for the base class" << nLog::report;
	throw;
}

}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fc420
void fn_006fc420()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fc430
void fn_006fc430()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x006fc440
void fn_006fc440()
{
	atexit(fn_004bd431);
}
