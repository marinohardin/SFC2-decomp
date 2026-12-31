//	tEntityConnector.h: tEntityConnector, a connector (RTTI: base tConnector).
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntityConnector_h
#define tEntityConnector_h 1

#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: the record held at +0x1c0 of tEntityConnector; a word of flags at +0x18, six values
// at +0x1bc. Its class is not known. 0x00496253 matches only with the test on the whole word;
// m19 is the word's second byte, which 0x0049629b's source tests.
class fn_00496253_record
{
public:
	char m00[0x18];
	union
	{
		long m18;
		struct
		{
			char m18_byte;
			unsigned char m19;
		};
	};
	char m1c[0x1bc - 0x1c];
	long m1bc[6];
};

// The constructor 0x004960ba calls tConnector's (0x0047f8af), builds six tValueI<tString> at
// +0x28 (0x40 bytes each: `eh vector constructor iterator` with 0x0043d2ef and 0x0043ac79),
// zeroes the dword at +0x1c0, sets the vftable 0x007a08bc and fills the six values and the six
// dwords at +0x1a8 in one loop. The destructor 0x00496179 destroys the six values and calls
// ~tConnector (0x00671710). The vftable has tConnector's three slots. Size 0x1c4 (RTTI's
// estimate; 0x00496330 allocates 0x1c4 bytes and calls the constructor 0x004960ba).
// The methods 0x004961be..0x0049639c follow the destructor and use the members at +0x28, +0x1a8
// and +0x1c0 (0x00496253 calls 0x00496214 with this in ecx).
class tEntityConnector : public tConnector
{
public:
	tEntityConnector();
	virtual ~tEntityConnector();
	// A member that ignores this: 0x0049629b calls it with this in ecx (`ret 8`).
	tString fn_004961be( long val );
	int fn_00496214( tString s );
	void fn_00496253();
	void fn_0049629b( fn_00496253_record *record );
	// Files the six values under "influence1".."influence6" (tConnector's 0x00482c00).
	void fn_0049639c();

	tValueI<tString> field_28[6];
	long field_1a8[6];
	// HYPOTHESIS: the record 0x00496253 reads (flags at +0x18, six values at +0x1bc).
	fn_00496253_record *field_1c0;
};

typedef char tEntityConnector_size_is_0x1c4[ sizeof( tEntityConnector ) == 0x1c4 ? 1 : -1 ];

#endif	// tEntityConnector_h
