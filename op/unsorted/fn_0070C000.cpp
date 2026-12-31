// Unit:      unsorted/fn_0070C000.cpp
// Functions: 0x0070c770 to 0x0070cf60, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <ostream>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the global's name is not known.
extern bool g_00c7fc9e;

// FUNCTION: STARFLEETOP 0x0070c770
void fn_0070c770( bool value )
{
	g_00c7fc9e = value;
}

// MATCH-ONLY: defined in unsorted/fn_0074D6D4.cpp; called, never emitted here.
template<> std::ostream& std::ostream::flush();

// MATCH-ONLY: the library's member, written out so that the claim has a line of its own; inline, so
// that other units may emit their own copy.
// FUNCTION: STARFLEETOP 0x0070c780
template<>
inline std::ostream& std::ostream::write( const char* _S, std::streamsize _N )
{
	iostate _St = goodbit;
	const sentry _Ok( *this );
	if ( !_Ok )
		_St |= badbit;
	else
	{
		_TRY_IO_BEGIN
		if ( rdbuf()->sputn( _S, _N ) != _N )
			_St |= badbit;
		_CATCH_IO_END
	}
	setstate( _St );
	return ( *this );
}

// MATCH-ONLY: taking the address makes this unit emit the member above.
typedef std::ostream& ( std::ostream::*fn_0070c780_member )( const char*, std::streamsize );

fn_0070c780_member fn_emit_0070c780()
{
	return &std::ostream::write;
}

// MATCH-ONLY: the library's seek of the output stream, written out so that the claim has a line of
// its own; inline, so that other units may emit their own copy.
// FUNCTION: STARFLEETOP 0x0070c8e0
template<>
inline std::ostream& std::ostream::seekp( pos_type _P )
{
	if ( !fail() )
		rdbuf()->pubseekpos( _P, out );
	return ( *this );
}

// MATCH-ONLY: taking the address makes this unit emit the member above.
typedef std::ostream& ( std::ostream::*fn_0070c8e0_member )( std::ostream::pos_type );

fn_0070c8e0_member fn_emit_0070c8e0()
{
	return &std::ostream::seekp;
}

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_0070ca00_tree;
typedef std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> fn_0070ca00_value;

// FUNCTION: STARFLEETOP 0x0070ca00
template<> inline fn_0070ca00_value* fn_0070ca00_tree::iterator::operator->() const
{
	return ( &**this );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070ca00_value* ( fn_0070ca00_tree::iterator::*fn_0070ca00_member )() const;

fn_0070ca00_member fn_emit_0070ca00()
{
	return &fn_0070ca00_tree::iterator::operator->;
}

// MATCH-ONLY: the library's members below are written out as specializations so that each claim
// has a line of its own; inline, so that other units may emit their own copies.

// MATCH-ONLY: the library's increment, repeated here because VC6 does not expand the template's
// member into a specialization written after it.
template<> inline void fn_0070ca00_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// FUNCTION: STARFLEETOP 0x0070ca10
template<> inline fn_0070ca00_tree::iterator fn_0070ca00_tree::iterator::operator++( int )
{
	iterator _Tmp = *this;
	_Inc();
	return ( _Tmp );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070ca00_tree::iterator ( fn_0070ca00_tree::iterator::*fn_0070ca10_member )( int );

fn_0070ca10_member fn_emit_0070ca10()
{
	return &fn_0070ca00_tree::iterator::operator++;
}

// FUNCTION: STARFLEETOP 0x0070ca80
template<> inline std::streampos std::streambuf::pubseekoff( off_type _O, std::ios_base::seekdir _W, std::ios_base::openmode _M )
{
	return ( seekoff( _O, _W, _M ) );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef std::streampos ( std::streambuf::*fn_0070ca80_member )( std::streambuf::off_type, std::ios_base::seekdir, std::ios_base::openmode );

fn_0070ca80_member fn_emit_0070ca80()
{
	return &std::streambuf::pubseekoff;
}

// FUNCTION: STARFLEETOP 0x0070cc40
template<> inline fn_0070ca00_value::pair( const nDatabase::tID& _V1, const nDatabase::tStreamDatabaseStorage::tBlock& _V2 )
	: first( _V1 ), second( _V2 )
{
}

// MATCH-ONLY: instantiating the pair makes this unit emit the inline constructor.
template struct std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>;

typedef std::vector<nDatabase::tStreamDatabaseStorage::tBlock> fn_0070ce80_vector;

// FUNCTION: STARFLEETOP 0x0070ce80
template<> inline fn_0070ce80_vector::size_type fn_0070ce80_vector::size() const
{
	return ( _First == 0 ? 0 : _Last - _First );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070ce80_vector::size_type ( fn_0070ce80_vector::*fn_0070ce80_member )() const;

fn_0070ce80_member fn_emit_0070ce80()
{
	return &fn_0070ce80_vector::size;
}
