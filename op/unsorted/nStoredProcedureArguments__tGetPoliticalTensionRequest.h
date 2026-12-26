//	nStoredProcedureArguments__tGetPoliticalTensionRequest.h
#if !defined( nStoredProcedureArguments__tGetPoliticalTensionRequest_h )
#define nStoredProcedureArguments__tGetPoliticalTensionRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"

// HYPOTHESIS: only what the stream functions need is declared.
namespace nStoredProcedureArguments { class tGetPoliticalTensionRequest : public nSwitch::tRequestWithResponse
	{
	public:
		class tGetPoliticalTensionResponse;

		tGetPoliticalTensionRequest();
		// HYPOTHESIS: the parameter names; the last two are the members at +0x18 and +0x1c.
		tGetPoliticalTensionRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, int32 param_3, int32 param_4 );
		virtual ~tGetPoliticalTensionRequest();
		// Slot 1 of the vftable.
		void fn_0054baea( nDataStore::tOutput& output ) const;
		// HYPOTHESIS: the original has only the one slot-2 override (fn_0054bb10 below); this
		// declaration keeps the class instantiable until the base declares tStreamable's StreamIn.
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: a stream-in by its body, in vftable slot 2 (vfunction3's) of this class and of
		// tScrapShipsRequest.
		void fn_0054bb10( nDataStore::tInput& input );
		// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
		tGetPoliticalTensionRequest* scalar_deleting_destructor( unsigned char flags );

		// Integers: the default constructor stores -1. They are read back through the float
		// operator (MATCH-ONLY casts), whose body the linker shares.
		int32 field_18;
		int32 field_1c;
	};
}

#endif
