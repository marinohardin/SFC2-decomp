//	nStoredProcedureArguments__tMetaMapDescStore.h
//
//	Name from the exe's RTTI (.?AVtMetaMapDescStore@nStoredProcedureArguments@@), whose base
//	is nSwitch::tRequestWithResponse. Vftable 0x007b0fac: the scalar deleting destructor
//	0x0054cd02, StreamOut 0x0054f76c, StreamIn 0x0054f794, then the base's slots.
//	Constructors 0x0054cccb and 0x0054cd53, destructor 0x0054cd1e.
//
#if !defined( nStoredProcedureArguments__tMetaMapDescStore_h )
#define nStoredProcedureArguments__tMetaMapDescStore_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tMetaMapDesc.h"

namespace nStoredProcedureArguments { class tMetaMapDescStore : public nSwitch::tRequestWithResponse
	{
	public:
		class tMetaMapDescStoreResponse;

		tMetaMapDescStore();
		// HYPOTHESIS: the parameters' names. 0x0054cd53 passes the first two on to the base and
		// copies the description into the member.
		tMetaMapDescStore( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const tMetaMapDesc& desc );
		// The destructor is the implicit one: 0x0054cd1e stores no vtable.

		// 0x0054f76c: the base's StreamOut, then the member at +0x18 through the tStreamable
		// operator (its tStreamable base at +0x20, converted with a null check); 0x0054f794
		// reads it back after the base's slot 2. tUpdatePreparedMissionRequest's vftable
		// shares 0x0054f76c.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: a tMetaMapDesc (0x54 bytes: a nDatabase::tDatabaseObject, whose
		// tStreamable base is at +8, then members up to +0x50), from the class's name and that
		// layout. The constructor at 0x0054cccb calls tMetaMapDesc's constructor 0x00538c7e on it.
		tMetaMapDesc field_18;
	};

}

typedef char nStoredProcedureArguments_tMetaMapDescStore_size_is_0x6c[ sizeof( nStoredProcedureArguments::tMetaMapDescStore ) == 0x6c ? 1 : -1 ];

#endif
