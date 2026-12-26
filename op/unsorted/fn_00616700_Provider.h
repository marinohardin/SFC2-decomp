//	fn_00616700_Provider.h: the provider object of the modem entry (vftable 0x007b6638).
// Evidence:  calls (original name and file unknown)

#ifndef fn_00616700_Provider_h
#define fn_00616700_Provider_h 1

#include <vector>

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/fn_00618850_owner.h"
#include "unsorted/fn_00618990_Element.h"

class c_004329af_entry;

// HYPOTHESIS: an element of the provider's own list: a string in a class with no virtual
// destructor, because 0x00618c80 destroys the elements with direct calls of 0x0060f6a0.
struct fn_00618d60_Entry
{
	fn_0060f640_str f0;
};

// HYPOTHESIS: the kind of 0x00618850's class with the number 3, the key of the modem's entry.
// 0x00618920 returns +0x1c (the connection data); 0x00618d60 copies the entries of a vector into
// its own vector at +0x70. The destructor is the compiler's: 0x00618c80 stores no vftable.
class fn_00616700_Provider : public fn_00618850_owner
{
public:
	fn_00616700_Provider( const fn_00618850_elem* a1, int a2, const void* a3 );
	void* fn_00618920();
	void fn_00618d60( std::vector< c_004329af_entry >* pEntries );
	void fn_00618df0( fn_0060f640_str& modem, fn_0060f640_str& phone );

	unsigned char m_24;	// HYPOTHESIS: the number of elements in use
	fn_00618990_Element m_28[3];
	std::vector< fn_00618d60_Entry > m_70;
	fn_0060f640_str m_80;
	fn_0060f640_str m_8c;
};

#endif	// fn_00616700_Provider_h
