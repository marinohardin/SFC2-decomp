//	Switch.h
//
//	The switch that carries messages between the client and the servers.
//	Only what the rebuilt functions need is declared yet.
//
#if !defined( Switch_h )
#define Switch_h

#include "Common/DataStore/DataStorePre.h"
#include "Switch/DataHandler.h"
#include "unsorted/nSwitch__tAddress.h"
// MATCH-ONLY: the members under this switch are declared only for the units that define them.
#ifdef SWITCH_UNNAMED_MEMBERS
#include "Common/Callback.h"
#include <list>
#endif

class fn_005d8703_ptr;
class fn_00713a20_e4_object;
class fn_00713a20_e8_object;
class fn_00714cb0_elem;

namespace nSwitch
{

	class tUniqueName;
	class tSwitchDirectory;
	class tInterSwitchConnection;

	// Name from the exe's RTTI (.?AVtSwitch@nSwitch@@).
	// HYPOTHESIS: fn_00713b20 returns the switch (its assertion reads fSwitch); fn_00714020
	// streams an object to the destination. Meta/MetaDatabase/AsyncDatabaseProcedures/Single/
	// AsyncDBSingle.cpp still holds a local copy of this declaration.
} namespace nSwitch { class tSwitch : public tDataHandler	// one line, so that tools/manifest.py sees the namespace
	{
	public:
		tSwitch();	// 0x007136f0
		// 0x00713890. The argument is the default pipe the switch directory is built with.
		tSwitch( tSmartPtr<tInterSwitchConnection> defaultPipe );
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
#ifdef SWITCH_UNNAMED_MEMBERS
		// HYPOTHESIS: whether the byte at +0xbc is set and the directory says yes.
		bool fn_00713ed0();
		// HYPOTHESIS: registers the callback with the directory and returns where it was put.
		std::list< tCallback< long >* >::iterator fn_00714130( tCallback< long >* callback );
#endif
#ifdef SWITCH_CREATE_MEMBERS	// MATCH-ONLY: for the unit that calls them (Meta/Servers/ServerManager.cpp)
		// HYPOTHESIS: 0x00713b60 makes the one switch as the central one, 0x00713c60 as one connected
		// to the central switch (an assertion's text names centralSwitchConnection); both are called
		// on no object, and what they return, if anything, is ignored.
		static void fn_00713b60();
		static void fn_00713c60( tSmartPtr<tInterSwitchConnection> centralSwitchConnection );
		// MATCH-ONLY: declared so that these two can allocate the class; the base's slot is pure.
		// HYPOTHESIS: the body is 0x00714b90, claimed above under its address.
		virtual void fn_slot5( int32u arg1, int32u arg2 );
#endif
		// HYPOTHESIS: puts the handler into the switch and returns its address.
		tSmartPtr<tAddress> fn_00713f00( tDataHandler* handler );
		// HYPOTHESIS: 0x005d46d3 calls it on no object when everything stops; it lies among the
		// switch's functions.
		static void fn_00713da0();
		// HYPOTHESIS: a test on no object, made before the thread pool's state is asked for.
		static bool fn_00713de0();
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

	protected:
		// The members the constructor fills after tDataHandler's 0xb4 bytes.
		// +0xb4: a tCentralObjectDirectory. HYPOTHESIS: the smart pointer's functions (0x00714cb0,
		// 0x00714cd0) are claimed on a placeholder element, so the member has its type.
		tSmartPtr<fn_00714cb0_elem>	f_b4;
		// +0xb8
		tSmartPtr<tSwitchDirectory>	f_b8;
		// +0xbc: built true.
		tInterlockedScalar<bool>	f_bc;
		// HYPOTHESIS: a smart pointer, built empty; the constructor's exception states show a
		// member with a destructor here. What it points to is not recovered.
		tSmartPtr<tRefCount>	f_dc;
		// HYPOTHESIS: built 60; its type is not recovered.
		int32	f_e0;
		// Two objects the destructor (0x00713a20) deletes; their classes are not recovered.
		fn_00713a20_e4_object	*f_e4;
		fn_00713a20_e8_object	*f_e8;
	};

};

#endif
