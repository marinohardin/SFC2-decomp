//	fn_00727a40_owner.h: an object the switch's directories keep by name; class not recovered.

#ifndef fn_00727a40_owner_h
#define fn_00727a40_owner_h 1

#include "Common/BaseTypes.h"
#include "Common/SmartPtr.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/nSwitch__tUniqueName.h"

#include <map>

// MATCH-ONLY: the wrapper of the owner's map of addresses, with a conversion for 0x00727a70, which
// casts the member to a pointer to the wrapper.
class fn_00727a40_addresses : public tSingleAccessWrapper< std::map< int32u, nSwitch::tAddress > >
{
public:
	typedef tSingleAccessWrapper< std::map< int32u, nSwitch::tAddress > > iWrapper;

	fn_00727a40_addresses( std::map< int32u, nSwitch::tAddress >* pointer ) : iWrapper( pointer ) {}
	operator iWrapper*() { return this; }
};

// MATCH-ONLY: a unit whose destructor expands ~tOptex may name another type of the same size here
// (unsorted/fn_00727370.cpp).
#ifndef FN_00727A40_OWNER_ADDRESSES
#define FN_00727A40_OWNER_ADDRESSES fn_00727a40_addresses
#endif

// HYPOTHESIS: the owner is unknown. The member at +0x30 is a smart pointer to an object whose
// tRefCount sits at +0xc; that the object is an nSwitch::tAddress is a guess from that offset.
class fn_00727a40_owner
{
public:
	// HYPOTHESIS: the key's type; the tree 0x00722c20 walks has 0x48-byte addresses at +0x10 of
	// its nodes, after a 4-byte key.
	typedef std::map< int32u, nSwitch::tAddress > iAddresses;

	// 0x007273e0, called on the 0x4c bytes the directory's slot 26 (0x00728b90) allocates.
	fn_00727a40_owner();
	~fn_00727a40_owner();	// 0x00727500
	tSmartPtr<nSwitch::tAddress> fn_00727a40();
	// HYPOTHESIS: 0x007276a0 takes the second argument of the directory's slot 21 (0x00722940).
	void fn_007276a0( int32u arg );
	// HYPOTHESIS: 0x00727890 takes the argument of the directory's slot 22 (0x007299b0).
	void fn_00727890( int32u arg );
	// HYPOTHESIS: 0x00727a70 locks a map of addresses and returns the access pointer.
	tSingleAccessWrapper< iAddresses >::iPtr fn_00727a70();

	// A member, not a base: neither the constructor nor the destructor stores a vftable.
	nSwitch::tUniqueName	field_00;
	tSmartPtr<nSwitch::tAddress>	m_30;
	FN_00727A40_OWNER_ADDRESSES	pad34;
};

// The size is the allocation's (0x00728c55).
typedef char fn_00727a40_owner_size_is_0x4c[ sizeof( fn_00727a40_owner ) == 0x4c ? 1 : -1 ];

#endif	// fn_00727a40_owner_h
