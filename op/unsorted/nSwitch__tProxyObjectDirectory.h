//	nSwitch__tProxyObjectDirectory.h
//
//	Name and base from the exe's RTTI (.?AVtProxyObjectDirectory@nSwitch@@), vftable 0x007bb99c.
//	Only what the rebuilt functions need is declared yet: the overrides are not.
//
#if !defined( nSwitch__tProxyObjectDirectory_h )
#define nSwitch__tProxyObjectDirectory_h

#include "Common/DataStore/DataStorePre.h"
#include "Switch/ObjectDirectory.h"

namespace nSwitch { class tProxyObjectDirectory : public tObjectDirectory
	{
	public:
		// HYPOTHESIS: the two message handlers are this class's: they call slot 26 of the object
		// directory's table and lie between this class's slots 32 (0x00724d70) and 5 (0x007254a0).
		void fn_00724fc0( const nDataStore::tBuffer* buffer );
		void fn_00725180( const nDataStore::tBuffer* buffer );
	};
}

#endif
