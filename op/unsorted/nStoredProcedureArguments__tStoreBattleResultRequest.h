//	nStoredProcedureArguments__tStoreBattleResultRequest.h
//
//	Name from the exe's RTTI (.?AVtStoreBattleResultRequest@nStoredProcedureArguments@@), whose
//	only base is nDataStore::tStreamable. Vftable 0x007b1f14 has three slots: the scalar
//	deleting destructor 0x0055ffa6, StreamOut 0x0054cf07 and StreamIn 0x0054ceec.
//	Constructors 0x0055ff6d and 0x0055ffc2, destructor 0x00560000.
//
#if !defined( nStoredProcedureArguments__tStoreBattleResultRequest_h )
#define nStoredProcedureArguments__tStoreBattleResultRequest_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/tBattles.h"

namespace nStoredProcedureArguments { class tStoreBattleResultRequest : public nDataStore::tStreamable
	{
	public:
		tStoreBattleResultRequest();
		// HYPOTHESIS: the argument's name.
		tStoreBattleResultRequest( const tBattles& battle );
		virtual ~tStoreBattleResultRequest();

		// Both stream the battle record through the tStreamable operators; neither calls a base.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the member's name. Its alignment puts it at +0x10.
		tBattles field_10;
	};

}

typedef char nStoredProcedureArguments_tStoreBattleResultRequest_size_is_0x248[ sizeof( nStoredProcedureArguments::tStoreBattleResultRequest ) == 0x248 ? 1 : -1 ];

#endif
