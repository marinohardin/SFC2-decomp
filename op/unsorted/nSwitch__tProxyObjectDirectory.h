//	nSwitch__tProxyObjectDirectory.h
//
//	Name and base from the exe's RTTI (.?AVtProxyObjectDirectory@nSwitch@@), vftable 0x007bb99c.
//	The overrides follow that table; slots 32 and 33 are new here. The other table, 0x007bb994, is
//	tRefCount's.
//
#if !defined( nSwitch__tProxyObjectDirectory_h )
#define nSwitch__tProxyObjectDirectory_h

#include "Common/DataStore/DataStorePre.h"
#include "Switch/ObjectDirectory.h"

namespace nSwitch { class tProxyObjectDirectory : public tObjectDirectory
	{
	public:
		tProxyObjectDirectory( tDataHandler *owner );	// 0x00723f90
		virtual ~tProxyObjectDirectory();	// slot 10; 0x00723fe0
		tProxyObjectDirectory* scalar_deleting_destructor( unsigned char flags );	// 0x00723fc0

		virtual void	fn_slot5( int32u arg1, int32u arg2 );	// 0x007254a0
		virtual void	fn_slot11( int32u arg );	// 0x007245b0
		virtual void	fn_slot12( tSmartPtr<tAddress> arg );	// 0x007245d0
		virtual void	fn_slot13( void );	// 0x00724940
		virtual tSmartPtr<tAddress>	fn_slot15( const tUniqueName& name, int32u arg2, bool arg3,
							const tAddress* arg4 );	// 0x00724000
		virtual tConstSmartPtr<tAddress>	fn_slot21( const tUniqueName& name, int32u arg2 );	// 0x00724250
		virtual void	fn_slot27( fn_00727a40_owner* entry );	// 0x00724450
		// HYPOTHESIS: the argument's type; slot 32 returns with ret 4, slot 33 with ret.
		virtual void	fn_slot32( int32u arg );	// 0x00724d70
		virtual void	fn_slot33( void );	// 0x00724bb0

		// HYPOTHESIS: the two message handlers are this class's: they call slot 26 of the object
		// directory's table and lie between this class's slots 32 (0x00724d70) and 5 (0x007254a0).
		void fn_00724fc0( const nDataStore::tBuffer* buffer );
		void fn_00725180( const nDataStore::tBuffer* buffer );
		// HYPOTHESIS: a third handler, for message 5; slot 5 passes it this object and the buffer.
		void fn_00725340( const nDataStore::tBuffer* buffer );
	};
}

#endif
