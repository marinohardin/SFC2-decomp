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
#include <vector>

#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tCompressedPosition.h"
#include "unsorted/tShip.h"

namespace nAsyncScoreProcedures { class tPostMissionTeamUpdate; }

// Defined by its qualified name: other namespaces declare a class of the same name.
class nAsyncScoreProcedures::tPostMissionTeamUpdate : public nSwitch::tAsyncProcedure
	{
	public:
		// The constructor, 0x005a0129.
		tPostMissionTeamUpdate();
		virtual ~tPostMissionTeamUpdate();
		// Slot 4 (0x005a16d9). HYPOTHESIS: tAsyncProcedure's signature.
		virtual void vfunction5();

	protected:
		// The destructor 0x005a030f destroys, last to first: a vector at 0x90, a vector at 0x80,
		// a tCompressedPosition at 0x68, a vector at 0x58 and a tID at 0x44. The three vectors
		// share one destructor body (0x0048333e).
		// HYPOTHESIS: the element type tShip, from that body's symbol; the gaps between the
		// members are not recovered.
		nDatabase::tID field_44;
		int8u field_54[0x58 - 0x54];
		std::vector<tShip> field_58;
		tCompressedPosition field_68;
		int8u field_7c[0x80 - 0x7c];
		std::vector<tShip> field_80;
		std::vector<tShip> field_90;
	};

// HYPOTHESIS: 0xa0 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncScoreProcedures_tPostMissionTeamUpdate_size_is_0xa0[ sizeof( nAsyncScoreProcedures::tPostMissionTeamUpdate ) == 0xa0 ? 1 : -1 ];

#endif
