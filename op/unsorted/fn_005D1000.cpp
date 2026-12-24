// Unit:      unsorted/fn_005D1000.cpp
// Functions: 0x005d1101 to 0x005d11f8, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tVerification.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0052aad3_Iterator.h"

// HYPOTHESIS: the map's stream-out; its values are written through the unsigned write, which the
// linker folded into 0x00535919.
// FUNCTION: STARFLEETOP 0x005d1101
nDataStore::tOutput& fn_005d1101( nDataStore::tOutput& output, const std::map<std::string, int, fn_0055dd78_less>& map )
{
	typedef std::map<std::string, int, fn_0055dd78_less> tMap;

	int32u size = map.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( tMap::const_iterator it = map.begin(); it != map.end(); ((fn_0052aad3_Iterator*)&it)->fn_0052aad3() )
	{
		output << (*it).first << (int32u)(*it).second;
	}

	return output;
}
