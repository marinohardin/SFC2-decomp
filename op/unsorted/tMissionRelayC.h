//	unsorted/tMissionRelayC.h
//
//	Used by Source/MetaClient/MetaClientMission/MissionRelayC.cpp and unsorted/tMissionRelayCreator.cpp.

#if !defined( tMissionRelayC_h )
#define tMissionRelayC_h

#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tObject_00583828.h"
#include "unsorted/tRelay.h"

class fn_005efe60_object;
namespace nStoredProcedureArguments { class tPushMatchedMission; }

// MATCH-ONLY: the wrapper of the mission's results (tSingleAccessWrapper<fn_005efe60_object>). The
// exe folds its constructor from a pointer with the one claimed as tObject_00583828's, so the member
// is built through that name (which builds the optex too) and destroyed as the SDK's is, as
// fn_005c8efd_wrapper in unsorted/tChatCtlrS.h does.
// HYPOTHESIS: the pointee; a type of its own, so the wrapper's destructor is not 0x0042c72f's.
class fn_005efd2a_wrapper
{
public:
	class tLock
	{
	public:
		tLock( void* pointer ) { ( (tObject_00583828*)( (void**)this - 1 ) )->tObject_00583828::tObject_00583828( pointer ); }
		__forceinline ~tLock() { ( (tOptex*)this )->~tOptex(); }

		char	m_00[sizeof( tOptex )];
	};

	fn_005efd2a_wrapper( void* pointer ) : m_04( pointer ) {}
	__forceinline ~fn_005efd2a_wrapper() { Delete(); }
	void Delete() { ( (tSingleAccessWrapper<fn_005efe60_object>*)this )->Delete(); }

	void*	m_00;
	tLock	m_04;
};

class tMissionRelayC : public tRelay
{
public:
	// HYPOTHESIS: the argument's type, from the creator's member.
	tMissionRelayC( void* param_1 );    // 0x005efd2a
	virtual ~tMissionRelayC();
	// HYPOTHESIS: slot 3 of the vtable (0x007b546c); kept as a new virtual under its old symbol.
	virtual bool vfunction4();
	// Slot 4 (0x005eff19): registers the six callbacks below.
	virtual void fn_slot4( void );
	// HYPOTHESIS: this class's, from its place in the unit; 0x005ec491 passes it the address of the
	// request it has read, by value.
	void fn_005f02a8( nSwitch::tAddress address );
	// HYPOTHESIS: these five are this class's, from their place in the unit; each makes one mission
	// procedure under the relay's lock. The parameter is the result type of the class's callback
	// (RTTI: tMemberCallback<tMissionRelayC,nSwitch::tAsyncProcedure**>).
	void fn_005f003d( nSwitch::tAsyncProcedure** result );
	void fn_005f00a7(nSwitch::tAsyncProcedure** result );
	void fn_005f0111( nSwitch::tAsyncProcedure** result );
	void fn_005f017b( nSwitch::tAsyncProcedure** result );
	void fn_005f01df( nSwitch::tAsyncProcedure** result );
	void fn_005f023e( nSwitch::tAsyncProcedure** result );
	void fn_005f0306( int32u value );
	// HYPOTHESIS: this class's, from its place in the unit; 0x005ebfbe passes it the request it has
	// read, by value, and the answer of 0x005ee15c.
	void fn_005f032d( nStoredProcedureArguments::tPushMatchedMission request, bool accepted );
	// HYPOTHESIS: 0x005edfc5 calls it once it has filled in the teams' results, with a flag.
	void fn_005f04b2( bool param_1 );

protected:
	int32u field_d0;
	nSwitch::tAddress field_d4;
	int32u field_11c;
	nSwitch::tAddress field_120;
	int32u field_168;
	fn_005efd2a_wrapper field_16c;
};

typedef char tMissionRelayC_size_is_0x184[sizeof(tMissionRelayC) == 0x184 ? 1 : -1];

#endif
