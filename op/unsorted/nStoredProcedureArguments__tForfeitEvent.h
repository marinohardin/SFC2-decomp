//	nStoredProcedureArguments__tForfeitEvent.h
//
//	Name from the exe's RTTI (.?AVtForfeitEvent@nStoredProcedureArguments@@), whose only base
//	is nDataStore::tStreamable. Vftable 0x007b13d4: the scalar deleting destructor 0x00550a63,
//	StreamOut 0x00550a00 and StreamIn 0x005509e2. Constructors 0x00550a1e and 0x00550ac3,
//	destructor 0x00550a7f.
//
#if !defined( nStoredProcedureArguments__tForfeitEvent_h )
#define nStoredProcedureArguments__tForfeitEvent_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/tHexPoint.h"

namespace nStoredProcedureArguments { class tForfeitEvent : public nDataStore::tStreamable
	{
	public:
		tForfeitEvent();
		// HYPOTHESIS: the two ints are the coordinates of the hex (0x00550ac3 passes them to
		// tHexPoint's constructor).
		tForfeitEvent( nDatabase::tID id, int x, int y );
		// No destructor is declared: 0x00550a7f stores no vtable, as VC6's implicit one.

		// 0x00550a00 and 0x005509e2 stream the members at +0xc and +0x1c through the
		// tStreamable operators, and nothing else (no base call).
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// Public: nAsyncMissionProcedures::tForfeitCharacter's callback 0x0057b07e reads field_0c.
		// HYPOTHESIS: the types. Both are streamables (the tStreamable operators); the first is
		// 0x10 bytes (the second starts at +0x1c) and the second 0x14 (the class is 0x30 bytes:
		// nAsyncMissionProcedures::tForfeitCharacter holds one at +0x48 and a std::string at
		// +0x78).
		nDatabase::tID field_0c;
		tHexPoint field_1c;
	};
};

typedef char nStoredProcedureArguments_tForfeitEvent_size_is_0x30[ sizeof( nStoredProcedureArguments::tForfeitEvent ) == 0x30 ? 1 : -1 ];

#endif
