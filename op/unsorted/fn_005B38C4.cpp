// Unit:      unsorted/fn_005B38C4.cpp
// Functions: 0x005b38c4 to 0x005b3dd4, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"
#include "unsorted/fn_005430ad_owner.h"

// HYPOTHESIS: a member of tTakeCensus: it walks the character vector at +0x64 and adds to the ID
// vector at +0x88 of that class's layout. It looks at no more than count characters and collects
// the IDs of those that hold the given value at +0x108 and have bit 2 of +0x114 set, bit 3 clear.
// FUNCTION: STARFLEETOP 0x005b3d32
void nAsyncMapProcedures::tTakeCensus::fn_005b3d32( int value, int count )
{
	for( std::vector<tServCharacter>::iterator i = field_64.begin(); i != field_64.end() && count > 0; i++, count-- )
	{
		// HYPOTHESIS: 0x00543495 is declared on the record's other name, fn_005430ad_owner.
		if( ((fn_005430ad_owner*)i)->fn_00543495() == value && i->fn_005433e8() && !i->fn_005433f4() )
		{
			nDatabase::tID id = i->GetID();
			field_88.push_back( id );
		}
	}
}
