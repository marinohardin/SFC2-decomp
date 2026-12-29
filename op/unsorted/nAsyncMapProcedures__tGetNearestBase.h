//	nAsyncMapProcedures__tGetNearestBase.h
//
//	Name from the exe's RTTI. The constructor is 0x005ac098, in unsorted/nAsyncMapProcedures__tGetNearestBase_005AC098.cpp.
//
#if !defined( nAsyncMapProcedures__tGetNearestBase_h )
#define nAsyncMapProcedures__tGetNearestBase_h

#include "Switch/AsyncProcedure.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"

namespace nAsyncMapProcedures { class tGetNearestBase : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter.
		tGetNearestBase( void* relay );
		virtual ~tGetNearestBase();
		// HYPOTHESIS: the callback the constructor registers for message 0x19.
		void fn_005ac17b( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: member names are not recovered.
		void* field_44;
		nStoredProcedureArguments::tGetNearestBaseRequest field_48;
	};
}

#endif
