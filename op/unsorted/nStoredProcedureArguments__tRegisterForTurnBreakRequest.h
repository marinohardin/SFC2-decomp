//	nStoredProcedureArguments__tRegisterForTurnBreakRequest.h
//
//	Name from the exe's RTTI (.?AVtRegisterForTurnBreakRequest@nStoredProcedureArguments@@).
//	Its tUniqueName member at +0x18 and the destructor's inlined calls follow the map initialize
//	procedure, which builds one on the stack.
//
#if !defined( nStoredProcedureArguments__tRegisterForTurnBreakRequest_h )
#define nStoredProcedureArguments__tRegisterForTurnBreakRequest_h

#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tResponse.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCurrentTime.h"

namespace nStoredProcedureArguments
{

	class tRegisterForTurnBreakRequest : public nSwitch::tRequestWithResponse
	{
	public:
		tRegisterForTurnBreakRequest();
		// 0x0054f224 copies the name at +0x18 and stores the fourth argument
		// at +0x48. The map initialize procedure passes 1 for that argument.
		tRegisterForTurnBreakRequest( tSmartPtr<tObject_005d3679> replyAddress, int32 param_2, const nSwitch::tUniqueName& name, int32 param_4 );

		virtual	void StreamOut( nDataStore::tOutput& output ) const;
		virtual	void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: nested, as the unit name of its constructor 0x0054f0b9 says.
		class tRegisterForTurnBreakResponse : public nSwitch::tResponse
		{
		public:
			tRegisterForTurnBreakResponse();
			tRegisterForTurnBreakResponse( const tCurrentTime& time );
			virtual	void StreamOut( nDataStore::tOutput& output ) const;
			virtual	void StreamIn( nDataStore::tInput& input );

		protected:
			// The member at +0x10: the constructors build it through tCurrentTime's (0x005c7d70 and
			// the copy 0x0042739e).
			tCurrentTime field_10;
		};

	protected:
		nSwitch::tUniqueName field_18;
		int32 field_48;	// HYPOTHESIS: the constructor's last argument.
	};

};

#endif
