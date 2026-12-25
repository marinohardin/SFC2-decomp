// Unit:      unsorted/nStoredProcedureArguments__tMetaMapDescStore__tMetaMapDescStoreResponse.cpp

#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaMapDesc.h"
#include "unsorted/fn_0054cec5_owner.h"

namespace nStoredProcedureArguments { class tMetaMapDescStore::tMetaMapDescStoreResponse : public nSwitch::tResponse
	{
	public:
		tMetaMapDescStoreResponse();
		tMetaMapDescStoreResponse( const tMetaMapDesc& desc );
		// The destructor is the implicit one: 0x0054ce43 stores no vftable.

	protected:
		tMetaMapDesc m_10;
	};

}

// FUNCTION: STARFLEETOP 0x0054cdee
nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStoreResponse::tMetaMapDescStoreResponse()
	: tResponse( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0054ce27 ??_GtMetaMapDescStoreResponse@tMetaMapDescStore@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the original's stores no vftable, so the class declares none.
// FUNCTION: STARFLEETOP 0x0054ce43 ??1tMetaMapDescStoreResponse@tMetaMapDescStore@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054ce78
nStoredProcedureArguments::tMetaMapDescStore::tMetaMapDescStoreResponse::tMetaMapDescStoreResponse( const tMetaMapDesc& desc )
	: tResponse( 0 )
{
	// MATCH-ONLY: tMetaMapDesc's assignment, called under the name it is claimed by.
	((fn_0054cec5_owner&)m_10).fn_0054cec5( (const fn_0054cec5_owner&)desc );
}
