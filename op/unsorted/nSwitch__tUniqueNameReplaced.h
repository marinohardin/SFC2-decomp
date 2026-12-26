//	nSwitch__tUniqueNameReplaced.h
//
//	Name from the exe's RTTI (.?AVtUniqueNameReplaced@nSwitch@@, base tStreamable), vftable
//	0x007bb964.
//
#if !defined( nSwitch__tUniqueNameReplaced_h )
#define nSwitch__tUniqueNameReplaced_h

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tUniqueName.h"
#include "unsorted/nSwitch__tAddress.h"

// The members follow the stream functions, which nSwitch::tFindUniqueName::tResponse shares. The
// destructor 0x00722fe0 stores no vtable pointer, as only VC6's implicit destructor does, so the
// class declares none.
namespace nSwitch { class tUniqueNameReplaced : public nDataStore::tStreamable
	{
	public:
		tUniqueNameReplaced* scalar_deleting_destructor( unsigned char flags );
		virtual void StreamOut( nDataStore::tOutput& output ) const;	// 0x0072ea70
		virtual void StreamIn( nDataStore::tInput& input );	// 0x0072eaa0

	protected:
		// HYPOTHESIS: the handler 0x00725180 reads both members and 0x00722c20 sets them; how the
		// original reaches them is unknown.
		friend class tCentralObjectDirectory;
		friend class tProxyObjectDirectory;

		tUniqueName field_0c;
		tAddress field_3c;
	};
}

// HYPOTHESIS: 0x84, the end of the last member; no allocation confirms it.
typedef char nSwitch_tUniqueNameReplaced_size_is_0x84[ sizeof( nSwitch::tUniqueNameReplaced ) == 0x84 ? 1 : -1 ];

#endif
