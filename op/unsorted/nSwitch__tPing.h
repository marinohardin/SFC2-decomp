//	nSwitch__tPing.h: name and base from the exe's RTTI, vftable 0x007bba48.

#ifndef nSwitch__tPing_h
#define nSwitch__tPing_h 1

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tAddress.h"

// No destructor is declared: slot 0 (0x00726ce0) is a body the linker shares with other classes.
namespace nSwitch { class tPing : public nDataStore::tStreamable
	{
	public:
		tPing();	// 0x00726d00
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x00726d50
		virtual void StreamIn( nDataStore::tInput& input );	// 0x00726d70

		tAddress field_0c;	// built by 0x00716a30, streamed by both slots
	};
}

// HYPOTHESIS: 0x54, the end of the last member; no allocation confirms it.
typedef char nSwitch__tPing_size_is_0x54[ sizeof( nSwitch::tPing ) == 0x54 ? 1 : -1 ];

#endif	// nSwitch__tPing_h
