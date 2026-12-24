//	fn_005c6e0f_entry.h: the entry of the map of relays, whose destructor is 0x005c6e0f.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005c6e0f_entry_h
#define fn_005c6e0f_entry_h 1

#include "Common/SmartPtr.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"

// HYPOTHESIS: a name with a counted pointer after it (+0x30, reference count at +0xc of the
// pointee, taken to be an address); the class is not identified.
struct fn_005c6e0f_entry
{
	// HYPOTHESIS: 0x005c63f6 and 0x005c727b, which the map's operator[] (0x005c7187) calls for an
	// empty entry and for the copy of it.
	fn_005c6e0f_entry();
	fn_005c6e0f_entry( const fn_005c6e0f_entry& other );
	// HYPOTHESIS: 0x005c6406 takes the two arguments of 0x005c6d63.
	fn_005c6e0f_entry( const nSwitch::tUniqueName& relay, int32u turns );
	~fn_005c6e0f_entry();
	fn_005c6e0f_entry& operator=( const fn_005c6e0f_entry& other );

	// HYPOTHESIS: whether the turn is a multiple of field_34.
	bool fn_005c6478( int32u turn );
	// HYPOTHESIS: returns the address.
	tSmartPtr<nSwitch::tAddress> fn_005c648c();

	nSwitch::tUniqueName name;
	tSmartPtr<nSwitch::tAddress> address;
	// HYPOTHESIS: the word the assignment copies last: the turns between two announcements.
	int32u field_34;
};

#endif // fn_005c6e0f_entry_h
