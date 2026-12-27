//	nSwitch__tUniqueNameClosed.h: name and base from the exe's RTTI (.?AVtUniqueNameClosed@nSwitch@@).

#ifndef nSwitch__tUniqueNameClosed_h
#define nSwitch__tUniqueNameClosed_h 1

#include "Common/DataStore/Streamable.h"
#include "unsorted/nSwitch__tUniqueName.h"

// No destructor is declared: 0x00722c20 expands it and stores no vtable pointer, as only VC6's
// implicit one does.
namespace nSwitch { class tUniqueNameClosed : public nDataStore::tStreamable
	{
	public:
		tUniqueNameClosed();	// 0x0072e7b0
		tUniqueNameClosed( const tUniqueName& name );	// 0x0072e820
		virtual void StreamOut( nDataStore::tOutput& output ) const;
		virtual void StreamIn( nDataStore::tInput& input );

	protected:
		tUniqueName field_0c;
	};
}

// HYPOTHESIS: 0x3c, the end of the last member; no allocation confirms it.
typedef char nSwitch__tUniqueNameClosed_size_is_0x3c[ sizeof( nSwitch::tUniqueNameClosed ) == 0x3c ? 1 : -1 ];

#endif	// nSwitch__tUniqueNameClosed_h
