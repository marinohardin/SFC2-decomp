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

	// HYPOTHESIS: only the members the rebuilt functions need.
	class tCentralObjectDirectory : public tObjectDirectory
	{
	public:
		// 0x00722850; the tSwitch constructor (0x007136f0) passes itself.
		tCentralObjectDirectory( tDataHandler* owner );
		virtual ~tCentralObjectDirectory();
		virtual int32u*	fn_slot21( int32u *result, int32u arg1, int32u arg2 );	// 0x00722940
		tCentralObjectDirectory* scalar_deleting_destructor( unsigned char flags );
		virtual tConstSmartPtr<tAddress>	fn_slot21( const tUniqueName& name, int32u arg2 );	// 0x00722940
		virtual void	fn_slot28( const tAddress& address, fn_00727a40_owner* entry );	// 0x00722c20
		// HYPOTHESIS: a message handler of this class: it calls slot 26 of the object directory's
		// table and lies between this class's functions and the proxy's.
		void fn_007230b0( const nDataStore::tBuffer* buffer );
		// Slot 5: dispatches a message to the three handlers, or to the base's asserting body.
		virtual void	fn_slot5( int32u arg1, int32u arg2 );	// 0x00723ac0
		// HYPOTHESIS: the two other handlers take the buffer, as 0x007230b0 does.
		void fn_00723700( const nDataStore::tBuffer* buffer );
		void fn_007232f0( const nDataStore::tBuffer* buffer );
	};

};

#endif
