// Unit:      unsorted/fn_00671AD0.cpp
// Functions: 0x00671ad0 to 0x00671ee0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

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

// HYPOTHESIS: 91.79%; only the two returns differ. The original shares one epilogue between them,
// the rebuilt one writes it out twice.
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
			( (tConnector *)(*it).second )->fn_00671820( (long)aNotifiee, (int)&value );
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
