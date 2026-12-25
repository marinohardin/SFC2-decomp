//	nSwitch__tInterSwitchConnection__tInterSwitchHeader.h: name and base from the exe's RTTI, vftable 0x007bb810.

#ifndef nSwitch__tInterSwitchConnection__tInterSwitchHeader_h
#define nSwitch__tInterSwitchConnection__tInterSwitchHeader_h 1

#include "Common/DataStore/Streamable.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/nSwitch__tAddress.h"

// No destructor is declared: slot 0 (0x0071d5e0) is a body the linker shares with other classes.
namespace nSwitch { class tInterSwitchConnection::tInterSwitchHeader : public nDataStore::tStreamable
	{
	public:
		tInterSwitchHeader();	// 0x0071d580
		// 0x0071d650. HYPOTHESIS: the parameter names; 0x00716d70 copies the first.
		tInterSwitchHeader( const tAddress& address, int32 param_2 );
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x0071d6b0, shared
		virtual void StreamIn( nDataStore::tInput& input );	// 0x0071d8b0, shared

		tAddress field_0c;
		int32 field_54;	// cleared by the default constructor
	};
}

// HYPOTHESIS: 0x58, the end of the last member; no allocation confirms it.
typedef char nSwitch__tInterSwitchConnection__tInterSwitchHeader_size_is_0x58[ sizeof( nSwitch::tInterSwitchConnection::tInterSwitchHeader ) == 0x58 ? 1 : -1 ];

#endif	// nSwitch__tInterSwitchConnection__tInterSwitchHeader_h
