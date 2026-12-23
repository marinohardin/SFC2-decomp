//	nStoredProcedureArguments__tKillCharactersRequest.h
//
//	Name from the exe's RTTI (.?AVtKillCharactersRequest@nStoredProcedureArguments@@), whose
//	base is nSwitch::tRequestWithResponse. Vftable 0x007b18cc: the scalar deleting destructor
//	0x00555412, StreamOut 0x00558c3e, StreamIn 0x00558c5d, then the base's slots.
//	Constructors 0x005553ec, 0x00555463 and 0x005554c9, destructor 0x0055542e.
//
#if !defined( nStoredProcedureArguments__tKillCharactersRequest_h )
#define nStoredProcedureArguments__tKillCharactersRequest_h

#include "Common/Database/DatabaseID.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include <vector>

namespace nStoredProcedureArguments { class tKillCharactersRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tKillCharactersResponse;

		// 0x005553ec takes no argument; 0x00555463 hands its two to the base's constructor.
		// HYPOTHESIS: the parameter names; 0x005554c9 also fills +0x18.
		tKillCharactersRequest();
		tKillCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		tKillCharactersRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3 );
		// The destructor is implicit: 0x0055542e stores no vtable pointer before it destroys
		// +0x18 and calls the base's. A unit that emits it claims it by its decorated symbol.

		// 0x00558c3e: the base's StreamOut, then +0x18 through 0x0053d6fe; 0x00558c5d: the
		// base's slot 2, then +0x18 through 0x0053d754.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: the type, as tGetClientCharacterRequest declares the member it streams
		// with the same helper 0x0053d6fe; the class ends after it (no other member streams).
		std::vector<nDatabase::tID> field_18;
	};

}

typedef char nStoredProcedureArguments_tKillCharactersRequest_size_is_0x28[ sizeof( nStoredProcedureArguments::tKillCharactersRequest ) == 0x28 ? 1 : -1 ];

#endif
