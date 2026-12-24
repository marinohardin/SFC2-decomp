//	nSwitch__tCentralObjectDirectory.h
//
//	Only what the rebuilt functions need is declared.
//
#if !defined( nSwitch__tCentralObjectDirectory_h )
#define nSwitch__tCentralObjectDirectory_h

#include "Common/DataStore/DataStorePre.h"
#include "Switch/ObjectDirectory.h"

namespace nSwitch
{

	// HYPOTHESIS: only the members the deleting destructor and the handler need.
	class tCentralObjectDirectory : public tObjectDirectory
	{
	public:
		virtual ~tCentralObjectDirectory();
		tCentralObjectDirectory* scalar_deleting_destructor( unsigned char flags );
		// HYPOTHESIS: a message handler of this class: it calls slot 26 of the object directory's
		// table and lies between this class's functions and the proxy's.
		void fn_007230b0( const nDataStore::tBuffer* buffer );
	};

};

#endif
