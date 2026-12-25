//	nStoredProcedureArguments__tMetaMapDescStore__tMetaMapDescStoreResponse.h
//
//	Name from the exe's RTTI. Its functions are in the unit of the same name.
//
#if !defined( nStoredProcedureArguments__tMetaMapDescStore__tMetaMapDescStoreResponse_h )
#define nStoredProcedureArguments__tMetaMapDescStore__tMetaMapDescStoreResponse_h

#include "unsorted/nStoredProcedureArguments__tMetaMapDescStore.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tMetaMapDesc.h"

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

#endif
