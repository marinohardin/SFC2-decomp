// Unit:      unsorted/fn_0070D000.cpp
// Functions: 0x0070d180 to 0x0070de70, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>

#include "Common/Database/Database.h"
#include "Common/Database/DatabaseID.h"

extern "C" int atexit(void (*func)(void));

typedef std::map<nDatabase::tID, nDatabase::tStreamDatabaseStorage::tBlock>::_Imp fn_0070d560_tree;

// MATCH-ONLY: the library's members below are written out as specializations so that each claim
// has a line of its own; inline, so that other units may emit their own copies.
// FUNCTION: STARFLEETOP 0x0070d560
template<> inline fn_0070d560_tree::_Pairii fn_0070d560_tree::equal_range( const nDatabase::tID& _Kv )
{
	_Nodeptr _X = _Root();
	_Nodeptr _U = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Kv, _Key( _X ) ) )
			_U = _X, _X = _Left( _X );
		else
			_X = _Right( _X );
	_X = _Root();
	_Nodeptr _L = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Key( _X ), _Kv ) )
			_X = _Right( _X );
		else
			_L = _X, _X = _Left( _X );
	return ( _Pairii( iterator( _L ), iterator( _U ) ) );
}

// FUNCTION: STARFLEETOP 0x0070d5e0
template<> inline void fn_0070d560_tree::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		_Erase( _Right( _Y ) );
		_Y = _Left( _Y );
		_Destval( &_Value( _X ) );
		_Freenode( _X );
	}
}

// FUNCTION: STARFLEETOP 0x0070d620
template<> inline void fn_0070d560_tree::_Init()
{
	_Nil = _Buynode( 0, _Black );
	_Isnil( _Nil ) = true;
	_Left( _Nil ) = 0, _Right( _Nil ) = 0;
	_Head = _Buynode( _Nil, _Red );
	_Lmost() = _Head, _Rmost() = _Head;
	_Size = 0;
}

// MATCH-ONLY: taking the address makes this unit emit the inline member.
typedef fn_0070d560_tree::_Pairii ( fn_0070d560_tree::*fn_0070d560_member )( const nDatabase::tID& );

fn_0070d560_member fn_emit_0070d560()
{
	return &fn_0070d560_tree::equal_range;
}

// MATCH-ONLY: taking the addresses, which only a derived class may, makes this unit emit the other
// two inline members above.
struct fn_0070d560_access : public fn_0070d560_tree
{
	typedef void ( fn_0070d560_tree::*tErase )( _Nodeptr );
	typedef void ( fn_0070d560_tree::*tInit )();

	static tErase fn_emit_0070d5e0();
	static tInit fn_emit_0070d620();
};

fn_0070d560_access::tErase fn_0070d560_access::fn_emit_0070d5e0()
{
	return &fn_0070d560_access::_Erase;
}

fn_0070d560_access::tInit fn_0070d560_access::fn_emit_0070d620()
{
	return &fn_0070d560_access::_Init;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070de60
void fn_0070de60()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070de70
void fn_0070de70()
{
	atexit(fn_004bd431);
}
