//	nSwitch__tAssignSwitchID.h: name and base from the exe's RTTI, vftable 0x007bb658.

#ifndef nSwitch__tAssignSwitchID_h
#define nSwitch__tAssignSwitchID_h 1

#include "Common/DataStore/Streamable.h"

// No destructor is declared: slot 0 (0x00714aa0) is a body the linker shares with nSwitch::tPong.
// The table's row for 0x007141c0 is not a constructor: it is a message handler that reads one.
namespace nSwitch { class tAssignSwitchID : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x00725bf0, shared
		virtual void StreamIn( nDataStore::tInput& input );	// 0x00716280, shared

		int32 field_0c;	// HYPOTHESIS: the switch ID; four bytes, streamed by both slots
	};
}

// HYPOTHESIS: 0x10, the end of the last member; no allocation confirms it.
typedef char nSwitch__tAssignSwitchID_size_is_0x10[ sizeof( nSwitch::tAssignSwitchID ) == 0x10 ? 1 : -1 ];

#endif	// nSwitch__tAssignSwitchID_h
