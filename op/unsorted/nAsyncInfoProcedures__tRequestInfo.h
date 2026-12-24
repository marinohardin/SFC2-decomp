//	nAsyncInfoProcedures__tRequestInfo.h
//
//	Name from the exe's RTTI (.?AVtRequestInfo@nAsyncInfoProcedures@@), vftable 0x007b4908. The
//	constructor is 0x005d14e4; scalar deleting destructor 0x005d1575, destructor 0x005d1591.
//
#if !defined( nAsyncInfoProcedures__tRequestInfo_h )
#define nAsyncInfoProcedures__tRequestInfo_h

#include "Switch/AsyncProcedure.h"

namespace nAsyncInfoProcedures { class tRequestInfo : public nSwitch::tAsyncProcedure
	{
	public:
		// HYPOTHESIS: the parameter's type; the constructor only stores it.
		tRequestInfo( void* param_1 );
		virtual ~tRequestInfo();

		// HYPOTHESIS: the callbacks for the messages the constructor registers, 2 and 3.
		void fn_005d159c( const nDataStore::tBuffer* buffer );
		void fn_005d162d( const nDataStore::tBuffer* buffer );

	protected:
		// HYPOTHESIS: the type; set from the constructor's parameter.
		void* field_44;
	};
}

#endif
