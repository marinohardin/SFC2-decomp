// Unit:      unsorted/nAsyncChatProcedures__tInitialize_005C8431.cpp
// Functions: 0x005c8431 to 0x005c8431, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncChatProcedures__tInitialize.h"
#include "unsorted/fn_005c952a_owner.h"
#include "unsorted/fn_005c954a_owner.h"
#include "unsorted/fn_005c9767_owner.h"
#include "unsorted/fn_0052aad3_Iterator.h"

// FUNCTION: STARFLEETOP 0x005c8431
void nAsyncChatProcedures::tInitialize::fn_005c8431( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();
	( (fn_005c954a_owner*)field_48 )->fn_005c954a();

	// HYPOTHESIS: the object returned is a tree with its head node pointer at +4; a node holds the
	// chat connection at +0xc and the vector of its channel seeds at +0x10.
	char* connections = ( (fn_005c952a_owner*)field_48 )->fn_005c952a();
	fn_0052aad3_Iterator it;
	for( it.ptr = ( *(fn_0052aad3_Node**)( connections + 4 ) )->left; it.ptr != *(fn_0052aad3_Node**)( connections + 4 ); it.fn_0052aad3() )
	{
		std::vector<nChat::tChannelSeed*>::iterator seed = ( (std::vector<nChat::tChannelSeed*>*)( (char*)it.ptr + 0x10 ) )->begin();
		for( ; seed != ( (std::vector<nChat::tChannelSeed*>*)( (char*)it.ptr + 0x10 ) )->end(); ++seed )
			( (fn_005c9767_owner*)field_48 )->fn_005ca06f( *(int*)( (char*)it.ptr + 0xc ), **seed );
	}
}
