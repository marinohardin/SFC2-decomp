//	Switch.h
//
//	The switch that carries messages between the client and the servers.
//	Only what the rebuilt functions need is declared yet.
//
#if !defined( Switch_h )
#define Switch_h

#include "Common/DataStore/DataStorePre.h"
#include "unsorted/nSwitch__tAddress.h"

namespace nSwitch
{

	class tUniqueName;
	class tDataHandler;

	// Name from the exe's RTTI (.?AVtSwitch@nSwitch@@).
	// HYPOTHESIS: fn_00713b20 returns the switch (its assertion reads fSwitch); fn_00714020
	// streams an object to the destination. Meta/MetaDatabase/AsyncDatabaseProcedures/Single/
	// AsyncDBSingle.cpp still holds a local copy of this declaration.
	class tSwitch
	{
	public:
		virtual ~tSwitch();
		// MATCH-ONLY: the compiler's deleting destructor (0x00713850), written out as a member.
		void* scalar_deleting_destructor(unsigned char flags);

		// HYPOTHESIS: hands a received message to the handler for its type (0 to 5); the types of
		// the two parameters are not recovered. The handlers are named by address.
		void fn_00714b90( int32 type, void* message );
		void fn_007141c0( void* message );
		void fn_00714380( void* message );
		void fn_00714570( void* message );
		void fn_007147f0( void* message );
		void fn_00714900( void* message );
		void fn_00714ac0( void* message );

		static tSwitch* fn_00713b20();
		// HYPOTHESIS: takes the handler out of the switch; ~tDataHandler passes itself.
		void fn_00713fb0( tDataHandler* handler );
		// HYPOTHESIS: returns the address of the handler with this name; 0x005d2bdc and the
		// functions after it pass a name made from a relay's typeid and keep the result.
		tSmartPtr<tAddress> fn_00713fd0( const tUniqueName& name );
		// HYPOTHESIS: a second send taking the same arguments; the map initialize procedure
		// passes NULL for the object.
		void fn_00714000( tAddress* destination, int flags, const nDataStore::tStreamable* object );
		void fn_00714020( tAddress* destination, int flags, const nDataStore::tStreamable* object );
	};

};

#endif
