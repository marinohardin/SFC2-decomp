//	nAsyncClientHelpListProcedures__tGetEmpireInfo.h: the client help list procedure that asks
//	for the empires' information.
// Evidence:  class (RTTI .?AVtGetEmpireInfo@nAsyncClientHelpListProcedures@@, base
//            nSwitch::tAsyncProcedure, vtable 0x007b5f94); its unit is
//            AsyncClientHelpListProcedures_GetEmpireInfo.cpp (assertion path)

#ifndef nAsyncClientHelpListProcedures__tGetEmpireInfo_h
#define nAsyncClientHelpListProcedures__tGetEmpireInfo_h 1

#include "Switch/AsyncProcedure.h"

// The destructor (0x00604639) stores the vtable and calls ~tAsyncProcedure, as
// nAsyncClientMapProcedures::tGetEmpireInfo's (0x005df80b) does; its constructor registers a
// member callback (0x0060455c).
// HYPOTHESIS: the members are those of nAsyncClientMapProcedures::tGetEmpireInfo, whose size
// (76) the class recovery gives this class too; no function of this class reads them yet.
namespace nAsyncClientHelpListProcedures { class tGetEmpireInfo; }

// Defined by its qualified name: nAsyncClientMapProcedures declares a class of the same name.
class nAsyncClientHelpListProcedures::tGetEmpireInfo : public nSwitch::tAsyncProcedure
	{
	public:
		// The constructor at 0x0060455c.
		// HYPOTHESIS: the parameter is the relay the help list panel passes; its type is not known.
		tGetEmpireInfo( void* relay );
		virtual ~tGetEmpireInfo();

		void fn_00604644( const nDataStore::tBuffer* buffer );
		void fn_00604764( const nDataStore::tBuffer* buffer );

	protected:
		void* fRelay;
		int32 field_48;
	};

typedef char nAsyncClientHelpListProcedures_tGetEmpireInfo_size_is_0x4c[sizeof(nAsyncClientHelpListProcedures::tGetEmpireInfo) == 0x4c ? 1 : -1];

#endif	// nAsyncClientHelpListProcedures__tGetEmpireInfo_h
