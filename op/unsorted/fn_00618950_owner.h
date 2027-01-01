//	fn_00618950_owner.h: the provider objects of the TCP/IP and the IPX connections.
// Evidence:  calls (original names and file unknown)

#ifndef fn_00618950_owner_h
#define fn_00618950_owner_h 1

#include "unsorted/fn_00618850_owner.h"
#include "unsorted/fn_00618990_Element.h"

// HYPOTHESIS: three kinds of 0x00618850's class (vftables 0x007b6630, 0x007b6634, 0x007b663c),
// told apart by the number each gives its base; their names are not known.
class fn_00618950_owner : public fn_00618850_owner
{
public:
	fn_00618950_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00618990( const char* pAddress, unsigned short port );

	unsigned char m_24;	// HYPOTHESIS: the number of elements in use
	fn_00618990_Element m_28[3];
	const char* m_70;
	unsigned short m_74;
};

class fn_00618af0_owner : public fn_00618850_owner
{
public:
	fn_00618af0_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00618b40();

	unsigned char m_24;	// HYPOTHESIS: the number of elements in use
	fn_00618990_Element m_28[3];
};

#endif	// fn_00618950_owner_h
