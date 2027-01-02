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
		// The callbacks the constructor registers for messages 3 to 10.
		void fn_005a09ac( const nDataStore::tBuffer* pBuffer );
		void fn_005a0b3f( const nDataStore::tBuffer* pBuffer );
		void fn_005a0dc9( const nDataStore::tBuffer* pBuffer );
		void fn_005a10fb( const nDataStore::tBuffer* pBuffer );
		void fn_005a1231( const nDataStore::tBuffer* pBuffer );
		void fn_005a12dd( const nDataStore::tBuffer* pBuffer );
		void fn_005a13cb( const nDataStore::tBuffer* pBuffer );
		void fn_005a1576( const nDataStore::tBuffer* pBuffer );
		// HYPOTHESIS: the return type; 0x005a10fb uses no result.
		void fn_005a0383();
		// HYPOTHESIS: the class and the signatures, from the calls in 0x005a09ac and 0x005a0b3f;
		// each is handed one of the ship vectors below and its result is not used.
		void fn_005a05e4( std::vector<tShip>& ships );
		void fn_005a069d( std::vector<tShip>* damagedShips );
		void fn_005a07b7( std::vector<tShip>* damagedShips );
		// HYPOTHESIS: the class and the signature, from the call in 0x005a0dc9, which hands it two
		// values it reads from a ship (0x00410223 and 0x0054628e) and uses no result.
		void fn_005a04ef( int32 param_1, int32 param_2 );

	protected:
		// The destructor 0x005a030f destroys, last to first: a vector at 0x90, a vector at 0x80,
		// a tCompressedPosition at 0x68, a vector at 0x58 and a tID at 0x44. The three vectors
		// share one destructor body (0x0048333e).
		// HYPOTHESIS: the element type tShip, from that body's symbol; the gaps between the
		// members are not recovered.
		nDatabase::tID field_44;
		// HYPOTHESIS: a flag; 0x005a10fb moves the character to the nearest base only when it
		// is clear.
		bool field_54;
		std::vector<tShip> field_58;
		tCompressedPosition field_68;
		// HYPOTHESIS: two flags, from the bytes the constructor clears.
		bool field_7c;
		bool field_7d;
		std::vector<tShip> field_80;
		std::vector<tShip> field_90;
	};

// HYPOTHESIS: 0xa0 bytes, the class recovery's estimate (no allocation seen).
typedef char nAsyncScoreProcedures_tPostMissionTeamUpdate_size_is_0xa0[ sizeof( nAsyncScoreProcedures::tPostMissionTeamUpdate ) == 0xa0 ? 1 : -1 ];

#endif
