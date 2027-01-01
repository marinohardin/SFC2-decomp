// Unit:      unsorted/fn_0070A000.cpp
// Functions: 0x0070a9c0 to 0x0070ac70, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_GROW	// MATCH-ONLY: _Grow of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_ERASE	// MATCH-ONLY: erase of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_TIDY	// MATCH-ONLY: _Tidy of basic_string is called, never emitted here
#include <ios>
#include <string>
#include <vector>
#include "Common/BaseTypes.h"
#include "Common/Object.h"
#include "Common/DataStore/Streamable.h"
#include "Common/DateAndTime.h"
#include "Common/Database/Database.h"
#include "Common/Database/FileDatabaseMgr.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
extern "C" int atexit(void (*func)(void));
// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

#include "unsorted/tMapObject.h"

// MATCH-ONLY: the library's destructor of this vector, written out so that the claim has a line of
// its own; inline, so that other units may emit their own copy.
// FUNCTION: STARFLEETOP 0x0070a9c0
template<>
inline std::vector<tMapObject>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes this unit emit the destructor above.
#pragma inline_depth( 0 )
void fn_emit_0070a9c0( std::vector<tMapObject>* v )
{
	v->~vector();
}
#pragma inline_depth()

typedef std::vector<nDatabase::tFileDatabaseMgr::tDatabaseInfo> fn_0070aa10_vector;

// MATCH-ONLY: the library's _Destroy of this vector, written out as above.
// FUNCTION: STARFLEETOP 0x0070aa10
template<>
inline void fn_0070aa10_vector::_Destroy( iterator _F, iterator _L )
{
	for ( ; _F != _L; ++_F )
		allocator.destroy( _F );
}

// MATCH-ONLY: never called; makes this unit emit the member above.
struct fn_emit_0070aa10_access : public fn_0070aa10_vector
{
	void destroyRange( iterator _F, iterator _L );
};

#pragma inline_depth( 0 )
void fn_emit_0070aa10_access::destroyRange( iterator _F, iterator _L )
{
	_Destroy( _F, _L );
}
#pragma inline_depth()

// MATCH-ONLY: the library's clear, written out as above.
// FUNCTION: STARFLEETOP 0x0070aa40
template<>
inline void std::basic_ios<char, std::char_traits<char> >::clear( iostate _St, bool _Ex )
{
	ios_base::clear( (iostate)( _Sb == 0 ? (int)_St | (int)badbit : (int)_St ), _Ex );
}

// MATCH-ONLY: taking the address makes this unit emit the member above.
typedef void ( std::ios::*fn_0070aa40_member )( std::ios_base::iostate, bool );

fn_0070aa40_member fn_emit_0070aa40()
{
	return &std::ios::clear;
}

// MATCH-ONLY: the library's copy of these elements, written out as above.
namespace std
{
// FUNCTION: STARFLEETOP 0x0070aa60
template<>
inline nDatabase::tFileDatabaseMgr::tDatabaseInfo* copy( nDatabase::tFileDatabaseMgr::tDatabaseInfo* _F,
	nDatabase::tFileDatabaseMgr::tDatabaseInfo* _L, nDatabase::tFileDatabaseMgr::tDatabaseInfo* _X )
{
	for ( ; _F != _L; ++_X, ++_F )
		*_X = *_F;
	return ( _X );
}
}

// MATCH-ONLY: never called; makes this unit emit the function above.
#pragma inline_depth( 0 )
nDatabase::tFileDatabaseMgr::tDatabaseInfo* fn_emit_0070aa60( nDatabase::tFileDatabaseMgr::tDatabaseInfo* first,
	nDatabase::tFileDatabaseMgr::tDatabaseInfo* last, nDatabase::tFileDatabaseMgr::tDatabaseInfo* destination )
{
	return std::copy( first, last, destination );
}
#pragma inline_depth()

// MATCH-ONLY: the library's subscript of a constant string, written out as above.
// FUNCTION: STARFLEETOP 0x0070aba0
template<>
inline std::string::const_reference std::string::operator[]( size_type _P0 ) const
{
	if ( _Ptr == 0 )
		return ( *_Nullstr() );
	else
		return ( _Ptr[_P0] );
}

// MATCH-ONLY: taking the address makes this unit emit the member above.
typedef std::string::const_reference ( std::string::*fn_0070aba0_member )( std::string::size_type ) const;

fn_0070aba0_member fn_emit_0070aba0()
{
	return &std::string::operator[];
}

// FUNCTION: STARFLEETOP 0x0070abf0
void fn_0070abf0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070ac00
void fn_0070ac00()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc9d; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ac40
// FUNCTION: STARFLEETOP 0x0070ac30
// FUNCTION: STARFLEETOP 0x0070ac20
fn_0074d41f_Object g_00c7fc9d;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fc9c; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ac80
// FUNCTION: STARFLEETOP 0x0070ac70
// FUNCTION: STARFLEETOP 0x0070ac60
fn_0074d8ad_Object g_00c7fc9c;
