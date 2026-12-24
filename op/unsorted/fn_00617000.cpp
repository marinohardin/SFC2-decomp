// Unit:      unsorted/fn_00617000.cpp
// Functions: 0x00617055 to 0x00617fb0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>

#include "unsorted/fn_00616000_Error.h"
#include "unsorted/MapObject.h"	// eMapObjectType

void fn_006123b0( const char* pText );

// HYPOTHESIS: the value kept in the map; 0x00614270 is its destructor.
class fn_00614270_Entry
{
public:
	~fn_00614270_Entry();
};

// HYPOTHESIS: the owner is not known; a member, as 0x00616fd0 is.
class fn_006172c0_owner
{
public:
	void fn_006172c0( std::map< long, long >* pEntries );
};

// The map type the executable's one copy of erase (0x00612e70) is named for.
typedef std::map< char, eMapObjectType > fn_00612e70_map;

// The analysis ends this function inside its catch block, as 0x00616fd0's.
// MATCH-ONLY: the casts name the shared erase by its one symbol.
// FUNCTION: STARFLEETOP 0x006172c0
void fn_006172c0_owner::fn_006172c0( std::map< long, long >* pEntries )
{
	try
	{
		if ( pEntries == 0 )
			throw fn_00616000_Error( "oldMap", fn_00619a20_Context() );
		std::map< long, long >::iterator it = pEntries->begin();
		while ( it != pEntries->end() )
		{
			if ( ( *it ).second != 0 )
				delete (fn_00614270_Entry*)( *it ).second;
			(fn_00612e70_map::iterator&)it = ( (fn_00612e70_map*)pEntries )->erase( (fn_00612e70_map::iterator&)it );
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
	}
}
