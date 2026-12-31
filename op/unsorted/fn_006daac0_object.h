//	fn_006daac0_object.h: fn_006d9a90_object with its destructor expanded, for WONAPI::PeerAuthOp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006daac0_object_h
#define fn_006daac0_object_h 1

#include "unsorted/fn_006d9a90_object.h"

// MATCH-ONLY: the keyed object of fn_006d9a90_keyed.h, for 0x006daac0, which calls _Tidy for both
// strings where 0x006da980 expands it for the first.
class fn_006daac0_keyed
{
public:
	~fn_006daac0_keyed()
	{
		typedef std::string tText;
		reinterpret_cast< tText* >( m1058 )->tText::~tText();
		reinterpret_cast< tText* >( m1048 )->tText::~tText();
	}

	unsigned long m0000[ 0x1048 / 4 ];
	char m1048[ 0x10 ];	// the first string
	char m1058[ 0x10 ];	// the second string
	unsigned long m1068[ 0x4c / 4 ];
};

// MATCH-ONLY: what fn_006d9a90_object destroys, in its order.
class fn_006daac0_members
{
public:
	fn_006d9a90_ref field_00;
	int field_04;
	fn_006daac0_keyed field_08;
	fn_006daac0_keyed field_10bc;
	unsigned char field_2170;
	bool field_2171;
	fn_006d9a90_ref field_2174;
	fn_006d9a90_ref field_2178;
	int field_217c;
};

// MATCH-ONLY: a fn_006d9a90_object by a name of its own: built by that class's constructor
// (0x006d9a90), and destroyed by the members above, so that 0x006daac0 expands the destructor that is
// claimed at 0x006da980.
class fn_006daac0_object
{
public:
	fn_006daac0_object()
	{
		reinterpret_cast< fn_006d9a90_object* >( this )->fn_006d9a90_object::fn_006d9a90_object();
	}
	~fn_006daac0_object()
	{
		reinterpret_cast< fn_006daac0_members* >( this )->fn_006daac0_members::~fn_006daac0_members();
	}

	unsigned long m0000[ sizeof( fn_006d9a90_object ) / 4 ];
};

#endif	// fn_006daac0_object_h
