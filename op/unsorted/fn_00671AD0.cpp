// Unit:      unsorted/fn_00671AD0.cpp
// Functions: 0x00671ad0 to 0x00671ee0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: VC6 writes out the epilogue at each return in the first function of the file and shares
// one in the later ones, as the original's 0x00671ad0 does. The stream initializer that this header
// defines is compiled before it.
#include <iostream>
#include "Tiger/tstring.h"
#include <map>

#include "unsorted/tConnectManager.h"
#include "unsorted/tConnector.h"
#include "unsorted/tObject_00c68b98.h"

// HYPOTHESIS: the object at 0x00c68b98 is the map of the connectors by name. The mapped type is
// written int, as in the symbol of the _Lbound (0x00684790) the original shares between its maps.
typedef std::map<tString, int, less_ss> fn_00c68b98_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_00c68b98_map::_Imp::_Nodeptr fn_00c68b98_map::_Imp::_Lbound( const tString& _Kv ) const;

// FUNCTION: STARFLEETOP 0x00671ad0
bool tConnectManager::fn_00671ad0( tNotifiee *aNotifiee, const char *aName )
{
	tString connector( aName );
	tString value;

	int32u dot = connector.find( ".", 0 );
	if ( dot < connector.mStrLen() )
	{
		value = connector.substr( dot + 1 );
		connector = connector.substr( 0, dot );
	}

	if ( g_00c68b98 )
	{
		fn_00c68b98_map::iterator it = ( (fn_00c68b98_map *)g_00c68b98 )->find( connector );
		if ( it != ( (fn_00c68b98_map *)g_00c68b98 )->end() )
		{
			( (tConnector *)(*it).second )->fn_00671820( aNotifiee, value );
			return true;
		}
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00671c80
void tConnectManager::fn_00671c80( tNotifiee *aNotifiee, const char *aName )
{
	tString connector( aName );

	int32u dot = connector.find( ".", 0 );
	if ( dot < connector.mStrLen() )
		connector = connector.substr( 0, dot );

	if ( g_00c68b98 )
	{
		fn_00c68b98_map::iterator it = ( (fn_00c68b98_map *)g_00c68b98 )->find( connector );
		if ( it != ( (fn_00c68b98_map *)g_00c68b98 )->end() )
			( (tConnector *)(*it).second )->fn_00401038( (long)aNotifiee );
	}
}

// HYPOTHESIS: the same map by the type of what it holds, which gives its insert a name of its own.
typedef std::map<tString, tConnector *, less_ss> fn_00671d80_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it (0x006722c0) and emits no copy of it.
template<> fn_00671d80_map::_Imp::_Pairib fn_00671d80_map::_Imp::insert( const value_type& _V );

// HYPOTHESIS: enters a connector in the map under its name, making the map first; the arguments are
// the connector and its name, passed as longs by 0x004d3592.
// HYPOTHESIS: 99.94%; every byte agrees and only the name of the insert at 0x006722c0 differs. The
// symbol table names it as the insert of the map of ints, the name 0x00627750 calls 0x00627a80 by.
// FUNCTION: STARFLEETOP 0x00671d80
void fn_00671d80( long arg1, long arg2 )
{
	if ( !g_00c68b98 )
		g_00c68b98 = (tObject_00c68b98 *)new fn_00c68b98_map;
	( *(fn_00671d80_map *)g_00c68b98 )[ (const char *)arg2 ] = (tConnector *)arg1;
}

// The destructor of a vector of two-byte elements, which the original shares with other vectors.
// MATCH-ONLY: the library's body, written out so that the claim has a line of its own.
// FUNCTION: STARFLEETOP 0x00671eb0
template<>
inline std::vector<unsigned short>::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the destructor above. Not a function
// of the original.
#pragma inline_depth( 0 )
void fn_emit_00671eb0( std::vector<unsigned short> *value )
{
	value->~vector();
}
#pragma inline_depth()
