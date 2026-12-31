//	tNotifierAgent.h
//
//	Name from the exe's RTTI. Constructor 0x005cb981, destructor 0x005cba09. Size 0xc from a
//	local in the map initialize procedure.
//
#if !defined( tNotifierAgent_h )
#define tNotifierAgent_h

#include <vector>

#include "Common/BaseTypes.h"
#include "Common/Database/DatabaseID.h"
#include "Common/SmartPtr.h"

namespace nStoredProcedureArguments
{
	class tNotifyEvent;
};

namespace nSwitch
{
	class tAddress;
	class tSwitch;
	class tUniqueName;
};

class tNotify;
// HYPOTHESIS: the 0x160-byte objects 0x005cbdd3 takes a list of; the class is not identified.
class fn_005cbdd3_object;
class fn_00538c01_owner;

class tNotifierAgent
{
public:
	tNotifierAgent();
	virtual ~tNotifierAgent();

	// 0x005cc674 and 0x005cc6db copy the relay name and pop two arguments.
	void fn_005cc674( const nSwitch::tUniqueName& name, int32 param_2 );
	// It copies the name and pops two arguments too.
	void fn_005cc09f( const nSwitch::tUniqueName& name, int32 param_2 );
	// The shape of 0x005cbf61, in the unit before.
	void fn_005cc050( const nDatabase::tID& id );
	void fn_005cc6db( const nSwitch::tUniqueName& name, int32 param_2 );

	// HYPOTHESIS: 0x00568b2e hands it the ID of each ship it repairs; 0x005682b2 the ID of each
	// ship it kills (0x005cba6e).
	void fn_005cba1f( const nDatabase::tID& id );
	void fn_005cba6e( const nDatabase::tID& id );
	// The same shape as its neighbours 0x005cba1f, 0x005cba6e and 0x005cbc48 (79 bytes each, the
	// argument's 0x006fd600 result passed on to a tNotifyEvent). 0x005692ff, a member of
	// nAsyncDatabaseProcedure::tStoreShips, passes it the address of its tID at +0x4c after
	// testing it with nDatabase::tID::IsValid (0x006fa440), on a local agent (0xc bytes).
	void fn_005cbbaa( const nDatabase::tID& id );
	// HYPOTHESIS: 0x00569c83 hands it the ID of the character whose stores it updated.
	void fn_005cbc48( const nDatabase::tID& id );
	// The same shape again, each with its own event constants.
	void fn_005cbb0c( const nDatabase::tID& id );
	void fn_005cbb5b( const nDatabase::tID& id );
	void fn_005cbbf9( const nDatabase::tID& id );
	void fn_005cbc97( const nDatabase::tID& id );
	void fn_005cbce6( const nDatabase::tID& id );
	void fn_005cbd35( const nDatabase::tID& id );
	void fn_005cbd84( const nDatabase::tID& id );
	void fn_005cbe01( const nDatabase::tID& id );
	void fn_005cbe74( const nDatabase::tID& id );
	void fn_005cbec3( const nDatabase::tID& id );
	void fn_005cbf12( const nDatabase::tID& id );
	void fn_005cbf61( const nDatabase::tID& id );
	// 0x005992f5 hands it the ID of the character that logged on, then calls 0x005cbfb0.
	void fn_005cbabd( const nDatabase::tID& id );
	// HYPOTHESIS: members by their use of this; 0x005cbff6's parameter is the owner of 0x00538c01.
	void fn_005cbfb0();
	void fn_005cbff6( const fn_00538c01_owner* object );
	// HYPOTHESIS: members too, by their use of this: each hands every ID of a list to one of the
	// functions above.
	void fn_005cbdd3( const std::vector< fn_005cbdd3_object >& list );
	void fn_005cbe50( const std::vector< nDatabase::tID >& ids );
	// HYPOTHESIS: the parameter type is taken from the callers, which pass a local tNotifyEvent.
	void fn_005cc7a9( const nStoredProcedureArguments::tNotifyEvent& event );
	// HYPOTHESIS: the parameter type is taken from the callers, which pass a local tNotify.
	void fn_005cc7bd( const tNotify& notify );
	// HYPOTHESIS: members of this class, as their neighbours are. Each builds a tNotify from its
	// own event constant, the ID, the name and param_2, and hands it to 0x005cc7bd.
	void fn_005cc16d( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc1e2( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc257( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc2cc( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc341( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc3b6( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc42b( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc4a0( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc515( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc58a( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	void fn_005cc5ff( const nSwitch::tUniqueName& name, int32 param_2, const nDatabase::tID& id );
	// The same shape without an ID: the tNotify gets -1 in its place.
	void fn_005cc106( const nSwitch::tUniqueName& name, int32 param_2 );
	void fn_005cc742( const nSwitch::tUniqueName& name, int32 param_2 );

protected:
	// HYPOTHESIS: the destructor 0x005cba09 releases a reference count 0xc into the object held
	// here, where nSwitch::tAddress has its tRefCount; the pointee's class is a guess from that.
	tSmartPtr<nSwitch::tAddress> field_04;
	// HYPOTHESIS: 0x005cc7bd sends through it, so it is the switch.
	nSwitch::tSwitch* field_08;
};

typedef char tNotifierAgent_size_is_0xc[ sizeof( tNotifierAgent ) == 0xc ? 1 : -1 ];

#endif
