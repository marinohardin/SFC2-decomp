// Unit:      unsorted/fn_005B38C4.cpp
// Functions: 0x005b38c4 to 0x005b3dd4, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nAsyncMapProcedures__tTakeCensus.h"
#include "unsorted/fn_005430ad_owner.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054efe0_owner.h"
#include "unsorted/fn_0054efe5_owner.h"
#include "unsorted/fn_005b776b_owner.h"
#include "unsorted/fn_005c45a7_Holder.h"
#include "unsorted/fn_005c45c7_Holder.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"

// HYPOTHESIS: the callback for the census request: keeps its two numbers, or the controller's where
// they are -1, and asks for the characters.
// MATCH-ONLY: the casts name the request's and the controller's getters as they are claimed;
// tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x005b38c4
void nAsyncMapProcedures::tTakeCensus::fn_005b38c4( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	field_a8 = ( (fn_0054efe0_owner&)field_48 ).fn_0054efe0() == -1
		? ( (fn_005c45a7_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c45a7()
		: ( (fn_0054efe0_owner&)field_48 ).fn_0054efe0();
	field_ac = ( (fn_0054efe5_owner&)field_48 ).fn_0054efe5() == -1
		? ( (fn_005c45c7_Holder*)( (fn_005b776b_owner*)field_44 )->fn_005b776b() )->FUN_005c45c7()
		: ( (fn_0054efe5_owner&)field_48 ).fn_0054efe5();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 16 ), false );
	field_1c->fn_00714020( field_74, 7, &request );
}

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
