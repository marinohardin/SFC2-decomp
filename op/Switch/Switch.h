//	Switch.h
//
//	The switch that carries messages between the client and the servers.
//	Only what the rebuilt functions need is declared yet.
//
#if !defined( Switch_h )
#define Switch_h

#include "Common/DataStore/DataStorePre.h"
#include "unsorted/nSwitch__tAddress.h"

class fn_005d8703_ptr;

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
		// HYPOTHESIS: takes an address's switch ID and returns the reference-counted object whose
		// text 0x0059a17e waits for.
		fn_005d8703_ptr fn_00714190( int32u switchID );
		// HYPOTHESIS: 0x00609c09 passes a word kept beside an object it then deletes; its type is
		// not recovered.
		void fn_00714150( int param_1 );
	};

};

#endif
