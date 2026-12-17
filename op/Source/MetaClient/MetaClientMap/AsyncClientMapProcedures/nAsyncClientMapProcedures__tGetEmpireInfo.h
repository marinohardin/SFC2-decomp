//	nAsyncClientMapProcedures__tGetEmpireInfo.h: the client map procedure that asks for the
//	empires' information.
// Evidence:  class (RTTI .?AVtGetEmpireInfo@nAsyncClientMapProcedures@@, base
//            nSwitch::tAsyncProcedure, vtable 0x007b4dbc)

#ifndef nAsyncClientMapProcedures__tGetEmpireInfo_h
#define nAsyncClientMapProcedures__tGetEmpireInfo_h 1

#include "Switch/AsyncProcedure.h"

namespace nAsyncClientMapProcedures { class tGetEmpireInfo; }

// Defined by its qualified name: nAsyncClientHelpListProcedures declares a class of the same name.
class nAsyncClientMapProcedures::tGetEmpireInfo : public nSwitch::tAsyncProcedure
	{
	public:
		// The parameter name is from the validate( relay ) text; its type is not known.
		tGetEmpireInfo( void* relay );
		virtual ~tGetEmpireInfo();

		void fn_005df816( const nDataStore::tBuffer* buffer );
		void fn_005df925( const nDataStore::tBuffer* buffer );

	protected:
		void* fRelay;
		// HYPOTHESIS: set to -1 at construction; meaning not known.
		int32 field_48;
	};

// 0x4c: the RTTI class recovery's 76, and the constructor's last store at +0x48.
typedef char nAsyncClientMapProcedures_tGetEmpireInfo_size_is_0x4c[sizeof(nAsyncClientMapProcedures::tGetEmpireInfo) == 0x4c ? 1 : -1];

#endif	// nAsyncClientMapProcedures__tGetEmpireInfo_h
