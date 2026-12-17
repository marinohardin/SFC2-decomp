//	unsorted/tServerWatchdog.h
//
//	tServerWatchdog, the base of the servers' watchdogs (tCharacterWatchdog, tChatWatchdog and
//	twelve others, which add no member: all are 0x78 bytes in the class recovery). Its functions
//	are in unsorted/tServerWatchdog.cpp and unsorted/fn_0058B000.cpp.
//
//	Name from the exe's RTTI (.?AVtServerWatchdog@@, derived from nSwitch::tCreateHandler). Its
//	vtable 0x007b4a20 keeps tCreateHandler's (0x007bb800) slots 1 (0x0071d460) and 2 (the
//	pure-virtual stub), replaces the destructor (slot 0, 0x005d4b34) and adds slots 3 to 7. The
//	slots keep the names the exact functions compile to (vfunction6, vfunction7), counted from 1.

#if !defined( tServerWatchdog_h )
#define tServerWatchdog_h

#include "unsorted/tMetaClientCreator.h"
#include "unsorted/nSwitch__tUniqueName.h"

class tServerWatchdog : public nSwitch::tCreateHandler
{
public:
	// HYPOTHESIS: the parameter names; the constructor copies `name` into field_44 and hands it to
	// tCreateHandler, and copies `text` into field_34.
	tServerWatchdog( const std::string& text, const nSwitch::tUniqueName& name );	// STARFLEETOP 0x005d4ac6
	virtual ~tServerWatchdog();					// STARFLEETOP 0x005d4b50

	// Slots 1 and 2 are tCreateHandler's, declared here because its header does not declare them
	// (tMetaClientCreator declares them the same way). Slot 1 (0x0071d460) calls slot 2 and
	// returns its result; slot 3 stores that result at +0x6c.
	virtual void*	vfunction2( void );
	virtual void	vfunction3( void ) = 0;
	// Slot 3 (0x005d4ba5): +0x74 = slot 1's result.
	virtual void	vfunction4( void );
	// Slot 4 (0x005d4bb2): when +0x74 is set, logs "Shutting down" with the member at +0x44,
	// calls slot 0 of the object at +0x74 with the address of a flag, sleeps until it is set,
	// clears +0x74 and logs "Shutdown complete".
	virtual void	vfunction5( void );
	// Slots 5 and 6 (0x0058b23f, 0x00591768) return the addresses of +0x34 and +0x44.
	virtual char*	vfunction6( void );
	virtual char*	vfunction7( void );
	// Slot 7 (0x005d4c2e): +0x74 != 0.
	virtual bool	vfunction8( void );

	// The destructor destroys a std::string at +0x34 and calls ~tUniqueName on +0x44. Slot 4 logs
	// field_44.
	// HYPOTHESIS: slot 3 and slot 4 use a pointer at +0x74 (an nSwitch::tDataHandler, whose slot 0
	// takes a pointer to a bool). It lies inside field_44 as long as tUniqueName is declared 0x34
	// bytes, which its header doubts.
	std::string				field_34;
	nSwitch::tUniqueName	field_44;
};

typedef char tServerWatchdog_size_is_0x78[sizeof(tServerWatchdog) == 0x78 ? 1 : -1];

#endif
