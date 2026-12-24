//	nStoredProcedureArguments__tMissionMatchEvent.h
//
//	Name from the exe's RTTI (.?AVtMissionMatchEvent@nStoredProcedureArguments@@), whose only
//	base is nDataStore::tStreamable. Vftable 0x007b1454: the scalar deleting destructor
//	0x00550f57, StreamOut 0x00551bd6 and StreamIn 0x00551bf2. Constructors 0x00550f1e and
//	0x00550fa8, destructor 0x00550f73.
//
#if !defined( nStoredProcedureArguments__tMissionMatchEvent_h )
#define nStoredProcedureArguments__tMissionMatchEvent_h

#include "Common/DataStore/Streamable.h"
#include "Common/Database/DatabaseID.h"

namespace nStoredProcedureArguments { class tMissionMatchEvent : public nDataStore::tStreamable
	{
	public:
		tMissionMatchEvent();
		// 0x00550fa8 takes the streamable by value (0x10 bytes, destroyed by the callee) and
		// the value of +0x1c. HYPOTHESIS: the parameter names.
		tMissionMatchEvent( nDatabase::tID id, long value );
		// No destructor is declared: 0x00550f73 stores no vtable, as VC6's implicit one.

		// 0x00551bd6 streams +0xc through the tStreamable operator, then +0x1c through
		// operator<<( int32u ) (0x00535919); 0x00551bf2 reads them back, the second with
		// operator>>( long& ) (0x00535998). Neither calls a base.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: public, as 0x0057c354 reads both members without a call; the original's
		// inline accessors are not recovered.
		// HYPOTHESIS: the type of the 0x10-byte streamable (the next member's offset).
		nDatabase::tID field_0c;
		// HYPOTHESIS: signedness; read as a long, written as an int32u.
		long field_1c;
	};
};

// HYPOTHESIS: the size; no use found shows a member after +0x1c.
typedef char nStoredProcedureArguments_tMissionMatchEvent_size_is_0x20[ sizeof( nStoredProcedureArguments::tMissionMatchEvent ) == 0x20 ? 1 : -1 ];

#endif
