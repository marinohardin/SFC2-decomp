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

namespace nStoredProcedureArguments
{

	class tStoreBattleResultRequest : public nDataStore::tStreamable
	{
	public:
		// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are
		// not recovered.
		tStoreBattleResultRequest();
		virtual ~tStoreBattleResultRequest();

		// 0x0054cf07 streams one member through the tStreamable operator: the member at +0x10,
		// whose tStreamable base is at +0x18 (converted with a null check), the layout of a
		// nDatabase::tDatabaseObject; 0x0054ceec reads it back. Neither calls a base.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the dword at +0xc. The member starts at +0x10, which 8-byte alignment of
		// a member holding a double would also explain.
		int8u field_0c[0x4];
		// HYPOTHESIS: the member's class and size are not recovered; only its first 0x10 bytes
		// (up to and including its tStreamable base) are certain.
		int8u field_10[0x18];
	};

}

// HYPOTHESIS: the size; only the member's start is known.
typedef char nStoredProcedureArguments_tStoreBattleResultRequest_size_is_0x28[ sizeof( nStoredProcedureArguments::tStoreBattleResultRequest ) == 0x28 ? 1 : -1 ];

#endif
