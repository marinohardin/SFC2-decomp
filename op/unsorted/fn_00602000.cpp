#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaClientPlayerListPanel.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddItem.h"
#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is unknown; a procedure like tCharacterInfoProcedure.
class fn_006020f9_object : public nSwitch::tAsyncProcedure
{
public:
	// HYPOTHESIS: the callback for a client character message.
	void fn_006020f9( const nDataStore::tBuffer* buffer );

protected:
	tMetaClientPlayerListPanel* field_44;
};

// FUNCTION: STARFLEETOP 0x006020f9
void fn_006020f9_object::fn_006020f9( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse response;
	input >> response;

	fn_00719050();

	field_44->fn_00603aac( response.fn_0058c2e1() );
}

// HYPOTHESIS: returns the thread state whose default use the optex takes; the name is not known.
tThreadState *fn_005d4c97();

// MATCH-ONLY: the manifest reads a global's definition only without a parameter list.
#define DEFAULT_THREAD_USE fn_005d4c97()->DefaultThreadObjectUse()

// HYPOTHESIS: a global optex at 0x00c3a138; the original's name is not known.
// FUNCTION: STARFLEETOP 0x0060239d
// FUNCTION: STARFLEETOP 0x0060237c
tOptex g_00c3a138 = DEFAULT_THREAD_USE;

// FUNCTION: STARFLEETOP 0x006023c4
tMetaClientPlayerListPanel::tMetaClientPlayerListPanel()
	: field_13c( 0 ),
	field_140( 0 ),
	field_144( 0 ),
	field_148( 0 ),
	field_14c( 0 ),
	field_160( new std::vector< void* > ),
	field_178( new std::vector< void* > ),
	field_190( new std::vector< void* > )
{
}
