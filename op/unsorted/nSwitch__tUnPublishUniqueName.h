//	nSwitch__tUnPublishUniqueName.h: name and base from the exe's RTTI, vftable 0x007bbb58.

#ifndef nSwitch__tUnPublishUniqueName_h
#define nSwitch__tUnPublishUniqueName_h 1

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tAddress.h"

// No destructor is declared: 0x00723a50 stores no vtable pointer, as only VC6's implicit one does;
// the deleting destructor 0x0072ecb0 calls it.
namespace nSwitch { class tUnPublishUniqueName : public nDataStore::tStreamable
	{
	public:
		tUnPublishUniqueName();	// 0x0072ec40
		// 0x0072ecd0. HYPOTHESIS: the parameter names; 0x00715380 and 0x00716d70 copy them.
		tUnPublishUniqueName( const tUniqueName& name, const tAddress& address1, const tAddress& address2 );
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x0072ed50
		virtual void StreamIn( nDataStore::tInput& input );	// 0x0072ed90
		tUnPublishUniqueName* scalar_deleting_destructor( unsigned char flags );	// 0x0072ecb0

		tUniqueName field_0c;
		tAddress field_3c;
		tAddress field_84;
	};
}

// HYPOTHESIS: 0xcc, the end of the last member; no allocation confirms it.
typedef char nSwitch__tUnPublishUniqueName_size_is_0xcc[ sizeof( nSwitch::tUnPublishUniqueName ) == 0xcc ? 1 : -1 ];

#endif	// nSwitch__tUnPublishUniqueName_h
