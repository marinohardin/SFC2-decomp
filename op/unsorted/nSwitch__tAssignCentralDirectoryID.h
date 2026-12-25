//	nSwitch__tAssignCentralDirectoryID.h: name and base from the exe's RTTI, vftable 0x007bb668.

#ifndef nSwitch__tAssignCentralDirectoryID_h
#define nSwitch__tAssignCentralDirectoryID_h 1

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tAddress.h"

// No destructor is declared: slot 0 (0x00714550) is a body the linker shares with other classes.
// The table's row for 0x00714380 is not a constructor: it is a message handler that reads one.
namespace nSwitch { class tAssignCentralDirectoryID : public nDataStore::tStreamable
	{
	public:
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x00725e10
		virtual void StreamIn( nDataStore::tInput& input );	// 0x00726010

		// HYPOTHESIS: the names; both slots stream the four bytes at +0xc, then the object at
		// +0x10, which 0x00714380 builds with tAddress's constructor.
		int32 field_0c;
		tAddress field_10;
	};
}

// HYPOTHESIS: 0x58, the end of the last member; no allocation confirms it.
typedef char nSwitch__tAssignCentralDirectoryID_size_is_0x58[ sizeof( nSwitch::tAssignCentralDirectoryID ) == 0x58 ? 1 : -1 ];

#endif	// nSwitch__tAssignCentralDirectoryID_h
