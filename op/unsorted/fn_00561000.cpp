// Unit:      unsorted/fn_00561000.cpp
// Functions: 0x005610f5 to 0x00561106, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBProcedure.h"
#include "Common/MemberCallback.h"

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

// HYPOTHESIS: a database procedure whose class is not identified; its callback is the function at
// 0x00561192.
class fn_00561106_object : public nAsyncDatabaseProcedure::tAsyncDatabaseProcedure
{
public:
	fn_00561106_object( nAsyncDatabaseProcedure::tAsyncDatabase* pDB );
	virtual ~fn_00561106_object();

protected:
	void fn_00561192( const nDataStore::tBuffer* pBuffer );
};

// FUNCTION: STARFLEETOP 0x00561106
fn_00561106_object::fn_00561106_object( nAsyncDatabaseProcedure::tAsyncDatabase* pDB ) : nAsyncDatabaseProcedure::tAsyncDatabaseProcedure( pDB )
{
	fn_00718f10( 0x13, new tMemberCallback<fn_00561106_object,const nDataStore::tBuffer*>( this, fn_00561192 ) );
	fn_00719050();
}
