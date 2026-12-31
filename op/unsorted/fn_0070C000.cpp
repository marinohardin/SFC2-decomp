// Unit:      unsorted/fn_0070C000.cpp
// Functions: 0x0070c770 to 0x0070cf60, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <ostream>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_0070cf60_insert.h"	// the tree's insert, which the map's insert below expands
#include "unsorted/fn_0070d680_tree.h"	// the iterator's increment, which operator++ below expands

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

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock> fn_0070c920_map;

// MATCH-ONLY: the library's member, written out so that the claim has a line of its own; inline, so
// that other units may emit their own copy.
// FUNCTION: STARFLEETOP 0x0070c920
template<> inline nDatabase::tStreamDatabaseStorage::tBlock& fn_0070c920_map::operator[]( const nDatabase::tID& _Kv )
{
	iterator _P = insert( value_type( _Kv, nDatabase::tStreamDatabaseStorage::tBlock() ) ).first;
	return ( ( *_P ).second );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef nDatabase::tStreamDatabaseStorage::tBlock& ( fn_0070c920_map::*fn_0070c920_member )( const nDatabase::tID& );

fn_0070c920_member fn_emit_0070c920()
{
	return &fn_0070c920_map::operator[];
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

// MATCH-ONLY: declared only: the two members below call the copies in unsorted/fn_0070D000.cpp
// (0x0070dcd0 and 0x0070d5e0).
template<> void fn_0070ca00_tree::iterator::_Dec();
template<> void fn_0070ca00_tree::_Erase( _Nodeptr _X );

// FUNCTION: STARFLEETOP 0x0070caa0
template<> inline fn_0070c920_map::_Pairib fn_0070c920_map::insert( const value_type& _X )
{
	_Imp::_Pairib _Ans = _Tr.insert( _X );
	return ( _Pairib( _Ans.first, _Ans.second ) );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070c920_map::_Pairib ( fn_0070c920_map::*fn_0070caa0_member )( const fn_0070c920_map::value_type& );

fn_0070caa0_member fn_emit_0070caa0()
{
	return &fn_0070c920_map::insert;
}

// FUNCTION: STARFLEETOP 0x0070cb90
template<> inline fn_0070ca00_tree::iterator fn_0070ca00_tree::erase( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Erase( _Root() );
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070ca00_tree::iterator ( fn_0070ca00_tree::*fn_0070cb90_member )( fn_0070ca00_tree::iterator, fn_0070ca00_tree::iterator );

fn_0070cb90_member fn_emit_0070cb90()
{
	return &fn_0070ca00_tree::erase;
}

// FUNCTION: STARFLEETOP 0x0070cc40
template<> inline fn_0070ca00_value::pair( const nDatabase::tID& _V1, const nDatabase::tStreamDatabaseStorage::tBlock& _V2 )
	: first( _V1 ), second( _V2 )
{
}

// MATCH-ONLY: instantiating the pair makes this unit emit the inline constructor.
template struct std::pair<const nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>;

typedef std::vector<nDatabase::tStreamDatabaseStorage::tBlock> fn_0070ce80_vector;

// MATCH-ONLY: the vector's _Destroy by the name the symbol table knows the folded copy (0x006dfe40)
// under, for the insert below.
class tCoopThread;
template<> void std::vector<tCoopThread*>::_Destroy( iterator _F, iterator _L );

class fn_0070cc80_vector : public std::vector<tCoopThread*>
{
public:
	void destroyRange( iterator _F, iterator _L ) { _Destroy( _F, _L ); }
};

template<> __forceinline void fn_0070ce80_vector::_Destroy( iterator _F, iterator _L )
{
	( (fn_0070cc80_vector*)this )->destroyRange( (tCoopThread**)_F, (tCoopThread**)_L );
}

template<> inline fn_0070ce80_vector::size_type fn_0070ce80_vector::size() const;	// 0x0070ce80, below

// FUNCTION: STARFLEETOP 0x0070cc80
template<> inline fn_0070ce80_vector::iterator fn_0070ce80_vector::insert( iterator _P, const nDatabase::tStreamDatabaseStorage::tBlock& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return ( begin() + _O );
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070ce80_vector::iterator ( fn_0070ce80_vector::*fn_0070cc80_member )( fn_0070ce80_vector::iterator, const nDatabase::tStreamDatabaseStorage::tBlock& );

fn_0070cc80_member fn_emit_0070cc80()
{
	return &fn_0070ce80_vector::insert;
}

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

// FUNCTION: STARFLEETOP 0x0070ceb0
template<> inline std::streambuf::streambuf()
{
	_Init();
}

// MATCH-ONLY: a derived class, for the protected constructor, makes this unit emit it.
class fn_0070ceb0_streambuf : public std::streambuf
{
public:
	fn_0070ceb0_streambuf();
};

#pragma inline_depth( 0 )
fn_0070ceb0_streambuf::fn_0070ceb0_streambuf()
{
}
#pragma inline_depth()

// MATCH-ONLY: taking the address makes this unit emit the tree's insert (0x0070cf60), which stands
// in unsorted/fn_0070cf60_insert.h.
typedef fn_0070ca00_tree::_Pairib ( fn_0070ca00_tree::*fn_0070cf60_member )( const fn_0070ca00_tree::value_type& );

fn_0070cf60_member fn_emit_0070cf60()
{
	return &fn_0070ca00_tree::insert;
}
