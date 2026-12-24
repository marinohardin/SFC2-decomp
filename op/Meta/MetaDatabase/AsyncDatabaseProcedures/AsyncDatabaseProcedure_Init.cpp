// Unit:      Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDatabaseProcedure_Init.cpp
// Functions: 0x00573e8e to 0x00573f6d, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDatabaseProcedure_Init.h"
#include "Common/MemberCallback.h"
#include "Common/Exceptions/Validate.h"

// The SDK's template bodies, which Common/Callback.h and Common/MemberCallback.h leave to the
// units that instantiate them.
template< typename tnResult >
tCallback<tnResult>::~tCallback()
{}

template< typename tnMemberClass, typename tnResult >
tMemberCallback<tnMemberClass,tnResult>::tMemberCallback<tnMemberClass,tnResult>( tnMemberClass* pMemberClass, iMemberFunction pMemberFunction ) :
	fpMemberClass( pMemberClass ),
	fpMemberFunction( pMemberFunction )
{}



// The original's assertions record the validates on lines 34 and 35.





// FUNCTION: STARFLEETOP 0x00573e8e
nAsyncDatabaseProcedure::tInit::tInit( tAsyncDatabase* pDB, void* relay ) : tAsyncDatabaseProcedure( pDB ),
	field_48( relay )
{
	validate( pDB );
	validate( relay );
	fn_00718f10( 0, new tMemberCallback<tInit,const nDataStore::tBuffer*>( this, fn_00573f6d ) );
	fn_00719050();
}

// MATCH-ONLY: only the deleting destructor is claimed. The call at 0x00573f54 goes to
// 0x00560585, which the harness knows as the base's destructor.
// FUNCTION: STARFLEETOP 0x00573f51
nAsyncDatabaseProcedure::tInit::~tInit()
{
}
