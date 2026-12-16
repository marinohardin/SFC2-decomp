//	nStoredProcedureArguments__tCauseTurnBreak.h
//
//	Name from the exe's RTTI (.?AVtCauseTurnBreak@nStoredProcedureArguments@@), whose base is
//	nSwitch::tRequestWithResponse; not the procedure nAsyncTimeProcedures::tCauseTurnBreak.
//	Vftable 0x007b1244: the scalar deleting destructor 0x0054f01d, StreamOut 0x0055f8b1 and
//	StreamIn 0x0055f8bd (bodies the exe shares with tMoveAIRequest's and tGetNotifies's), then
//	the base's slots. Constructors 0x0054f00b and 0x0054f039, destructor 0x0054f08d.
//
#if !defined( nStoredProcedureArguments__tCauseTurnBreak_h )
#define nStoredProcedureArguments__tCauseTurnBreak_h

#include "unsorted/nSwitch__tRequestWithResponse.h"

namespace nStoredProcedureArguments { class tCauseTurnBreak; }

	// Defined by its qualified name: nAsyncTimeProcedures declares a class of the same name.
	// The stream slots stream the base only, so the request has no member of its own.
	class nStoredProcedureArguments::tCauseTurnBreak : public nSwitch::tRequestWithResponse
	{
	public:
		// HYPOTHESIS: one of the two constructors takes no argument; the other's arguments are
		// not recovered.
		tCauseTurnBreak();
		tCauseTurnBreak( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 );
		virtual ~tCauseTurnBreak();

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );
	};

typedef char nStoredProcedureArguments_tCauseTurnBreak_size_is_0x18[ sizeof( nStoredProcedureArguments::tCauseTurnBreak ) == 0x18 ? 1 : -1 ];

#endif
