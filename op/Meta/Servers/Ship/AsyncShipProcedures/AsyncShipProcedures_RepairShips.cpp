// Unit:      Meta/Servers/Ship/AsyncShipProcedures/AsyncShipProcedures_RepairShips.cpp
// Functions: 0x005885dd to 0x00588869, 5 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/RepairShipsRequest.h"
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

// Name from the exe's RTTI.
namespace nAsyncShipProcedures { class tRepairShips : public nSwitch::tAsyncProcedure
{

public:
	// HYPOTHESIS: the parameter follows the sibling procedures of this namespace.
	tRepairShips( void* relay );
	virtual ~tRepairShips();
	// The callbacks the constructor registers for messages 6 to 9.
	void fn_00588772( const nDataStore::tBuffer* buffer );
	void fn_00588869( const nDataStore::tBuffer* buffer );
	void fn_00588a3a( const nDataStore::tBuffer* buffer );
	void fn_00588be3( const nDataStore::tBuffer* buffer );

protected:
	// HYPOTHESIS: the relay the procedure belongs to (the constructor stores its argument).
	void* field_44;
	// The address tAddressMgr::fn_005d2d7e returns.
	tSmartPtr<tObject_005d3679> field_48;
	nStoredProcedureArguments::tRepairShipsRequest field_4c;
};

}

using namespace nAsyncShipProcedures;

// FUNCTION: STARFLEETOP 0x005885dd
nAsyncShipProcedures::tRepairShips::tRepairShips( void* relay ) : field_44( relay ), field_48( tAddressMgr::Instance()->fn_005d2d7e() )
{
#line 38
	validate( relay );
	fn_00718f10( 6, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588772 ) );
	fn_00718f10( 7, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588869 ) );
	fn_00718f10( 8, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588a3a ) );
	fn_00718f10( 9, new tMemberCallback<tRepairShips,const nDataStore::tBuffer*>( this, fn_00588be3 ) );
	fn_00719050();
}
#line 61

// MATCH-ONLY: the body is empty on purpose; the bytes are the compiler's own member and base
// destruction, as in 0x00589a43.
// FUNCTION: STARFLEETOP 0x00588705
// FUNCTION: STARFLEETOP 0x00588721
nAsyncShipProcedures::tRepairShips::~tRepairShips()
{
}
