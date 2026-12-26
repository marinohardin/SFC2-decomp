//	nAsyncMapProcedures__tProcessBattle.h
//
//	Name from the exe's RTTI, vftable 0x007b3fc4. The constructor is 0x005b0833, the destructor
//	0x005b0a98; 0x005c180a allocates 0x1e0 bytes for one.
//
#if !defined( nAsyncMapProcedures__tProcessBattle_h )
#define nAsyncMapProcedures__tProcessBattle_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tPoliticalTensionMatrix.h"

// HYPOTHESIS: the members are those the constructor builds and the destructor destroys, at the
// offsets they use; their names are not recovered.
namespace nAsyncMapProcedures { class tProcessBattle : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameters follow the sibling procedures; the factory passes the map
		// relay and its +0xd4.
		tProcessBattle( void* relay, void* ctlr );
		virtual ~tProcessBattle();
		// HYPOTHESIS: the callbacks for the messages the constructor registers, 23 to 32.
		void fn_005b0b1e( const nDataStore::tBuffer* buffer );
		void fn_005b0c35( const nDataStore::tBuffer* buffer );
		void fn_005b0d32( const nDataStore::tBuffer* buffer );
		// 0x005b0eaf and 0x005b0ff0; both names are from the texts the functions log.
		void OnGetPoliticalTensionMatrixUpdated( const nDataStore::tBuffer* buffer );
		void OnGetHexUpdated( const nDataStore::tBuffer* buffer );
		void fn_005b211a( const nDataStore::tBuffer* buffer );
		void fn_005b22f6( const nDataStore::tBuffer* buffer );
		void fn_005b2451( const nDataStore::tBuffer* buffer );
		void fn_005b113c( const nDataStore::tBuffer* buffer );
		void fn_005b1368( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: taken to be this class's: the callbacks call both on the procedure, with no
		// arguments, and use no result.
		void fn_005b1662();
		void fn_005b1da0();
		// HYPOTHESIS: taken to be this class's too: 0x005b0ff0 calls the first with no arguments,
		// 0x005b113c the second with 2 or 8; neither uses a result.
		void fn_005b2066();
		void fn_005b25de( int32 param_1 );
		// HYPOTHESIS: 0x005b2066 calls it, on this object, when the value at +0x1d0 is not set.
		void fn_005b24fc();
		// HYPOTHESIS: taken to be this class's: the first reads this class's members at their offsets
		// and calls the second on the procedure with its own two arguments, an empire each.
		void fn_005b1c10( int32 param_1, int32 param_2 );
		void fn_005b2029( int32 param_1, int32 param_2 );
		// HYPOTHESIS: taken to be this class's: it reads this class's members at their offsets and
		// calls 0x005b2029 on the procedure. All three arguments are taken to be empires.
		void fn_005b1ce0( int32 param_1, int32 param_2, int32 param_3 );

	protected:
		nStoredProcedureArguments::tProcessBattleRequest field_44;
		// HYPOTHESIS: the constructor does not set these four. 0x005b0d32 has 0x005d987d fill in the
		// first two from the hex, and keeps the request's +0x30 and +0x34 in the others.
		int32 field_80;
		int field_84;
		int field_88;
		long field_8c;
		tMetaMapHex field_90;
		tPoliticalTensionMatrix field_160;
		void* field_1c0;
		void* field_1c4;
		int32 field_1c8;
		int32 field_1cc;
		int32 field_1d0;
		int32 field_1d4;
		tSmartPtr<tObject_005d3679> field_1d8;
		int8u field_1dc[0x4];
	};
}

typedef char nAsyncMapProcedures_tProcessBattle_size_is_0x1e0[ sizeof( nAsyncMapProcedures::tProcessBattle ) == 0x1e0 ? 1 : -1 ];

#endif
