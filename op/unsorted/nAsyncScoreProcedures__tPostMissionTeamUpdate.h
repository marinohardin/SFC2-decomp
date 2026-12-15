//	unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.h
//
//	nAsyncScoreProcedures::tPostMissionTeamUpdate, the score server's procedure that updates a
//	team after a mission. Its functions are in
//	unsorted/nAsyncScoreProcedures__tPostMissionTeamUpdate.cpp and unsorted/fn_005A1231.cpp.
//
//	Name from the exe's RTTI (.?AVtPostMissionTeamUpdate@nAsyncScoreProcedures@@, derived from
//	nSwitch::tAsyncProcedure). Its vtable 0x007b38fc keeps tAsyncProcedure's slots and replaces
//	the destructor (slot 0, 0x005a02f3; the destructor is 0x005a030f) and slot 4 (0x005a16d9).
//	The constructor (0x005a0129) is named in the symbol table after the class's callback.

#if !defined( nAsyncScoreProcedures__tPostMissionTeamUpdate_h )
#define nAsyncScoreProcedures__tPostMissionTeamUpdate_h

#include "Common/BaseTypes.h"
#include "Switch/AsyncProcedure.h"

namespace nAsyncScoreProcedures { class tPostMissionTeamUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		virtual ~tPostMissionTeamUpdate();
		// Slot 4 (0x005a16d9). HYPOTHESIS: tAsyncProcedure's signature.
		virtual void vfunction5();

	protected:
		// HYPOTHESIS: not recovered; the destructor has an exception frame, so a member with a
		// destructor lies here.
		int8u field_44[0xa0 - 0x44];
	};
}

// HYPOTHESIS: 0xa0 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncScoreProcedures_tPostMissionTeamUpdate_size_is_0xa0[ sizeof( nAsyncScoreProcedures::tPostMissionTeamUpdate ) == 0xa0 ? 1 : -1 ];

#endif
