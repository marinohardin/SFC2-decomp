//	nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse.h
//
//	Names from the exe's RTTI: the request (.?AVtRequestEmpireStatus@nStoredProcedureArguments@@,
//	base nSwitch::tRequestWithResponse, vftable 0x007b11f4, constructors 0x0054eddb and
//	0x0054ee10, destructor 0x0054ee6a) and its nested response (base nSwitch::tResponse,
//	vftable 0x007b11e4, constructor 0x0054ed9c, destructor 0x0054edd0). The request is
//	declared nowhere else, so it is declared here with its nested class.
//
#if !defined( nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse_h )
#define nStoredProcedureArguments__tRequestEmpireStatus__tRequestEmpireStatusResponse_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nStoredProcedureArguments { class tRequestEmpireStatus : public nSwitch::tRequestWithResponse
	{
	public:
		// Defined below by its qualified name, so that the manifest reads it.
		class tRequestEmpireStatusResponse;

		// 0x0054eddb takes no argument; 0x0054ee10 (ret 0xc) takes the base's two and the
		// dword at +0x18. HYPOTHESIS: the names and the last argument's type.
		tRequestEmpireStatus();
		tRequestEmpireStatus( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, long param_3 );
		virtual ~tRequestEmpireStatus();

		// Slots 1 and 2 are 0x0054ee75 and 0x0054b5e9, shared with tEconomicStatusRequest:
		// the base's stream slot, then the dword at +0x18.
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		long field_18;
	};
};

namespace nStoredProcedureArguments { class tRequestEmpireStatus::tRequestEmpireStatusResponse : public nSwitch::tResponse
	{
	public:
		tRequestEmpireStatusResponse();
		virtual ~tRequestEmpireStatusResponse();

		// 0x00555232: the dword at +0x10 through operator<<( int32u ) (0x00535919);
		// 0x0055524e: tResponse's slot 2 (0x00716280), then the dword through
		// operator>>( long& ) (0x00535998).
		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

	protected:
		// HYPOTHESIS: signedness and meaning.
		long field_10;
	};
};

typedef char nStoredProcedureArguments_tRequestEmpireStatus_size_is_0x1c[ sizeof( nStoredProcedureArguments::tRequestEmpireStatus ) == 0x1c ? 1 : -1 ];
// HYPOTHESIS: the response's size; no member streams after +0x10.
typedef char nStoredProcedureArguments_tRequestEmpireStatusResponse_size_is_0x14[ sizeof( nStoredProcedureArguments::tRequestEmpireStatus::tRequestEmpireStatusResponse ) == 0x14 ? 1 : -1 ];

#endif
