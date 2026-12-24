//	nSwitch__tResponse.h
//
//	Name from the exe's RTTI (.?AVtResponse@nSwitch@@). Its destructor is 0x00716270; the map
//	initialize procedure's turn break response destroys it through that call.
//
#if !defined( nSwitch__tResponse_h )
#define nSwitch__tResponse_h

#include "Common/DataStore/Streamable.h"

namespace nSwitch
{

	// HYPOTHESIS: derived from tStreamable; the size 0x10 follows the member the turn break
	// response holds at +0x10.
	class tResponse : public nDataStore::tStreamable
	{
	public:
		// HYPOTHESIS: the constructor (0x00716230) takes one argument it does not use; its
		// type is unknown.
		tResponse( int32 );
		virtual ~tResponse();

		// tStreamable's two stream slots, as the vtable at 0x007bb698 overrides them. Slot 1 is
		// 0x00725bf0, a body the linker shares with tDateAndTime::StreamOut (both stream the
		// member at +0xc); slot 2 is 0x00716280, which the analysis also gives to
		// nSwitch::tAssignSwitchID.
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

		// HYPOTHESIS: 0x00716310, called with 0 on a new response by 0x00565464; what it sets
		// is not known.
		void fn_00716310( int32 param_1 );

		// Both names are from the validate texts ("response.GetResult() ==
		// nSwitch::tResponse::kSuccess"), the value from the test for zero. The exe folds the
		// getter with nException::tBaseException::GetFile (0x006fd600), so a unit that calls it
		// defines it inline over that name.
		enum { kSuccess = 0 };
		int32 GetResult() const;

		int32	m_0c;
	};

};

// HYPOTHESIS: 0x10, the offset of the turn break response's own member; no allocation confirms it.
typedef char nSwitch_tResponse_size_is_0x10[ sizeof( nSwitch::tResponse ) == 0x10 ? 1 : -1 ];

#endif
