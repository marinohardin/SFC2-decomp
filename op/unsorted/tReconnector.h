//	tReconnector.h: tReconnector (RTTI, vtable 0x0079fa4c, 0x40 bytes), a tConnector.
// Evidence:  class (original file unknown)

#ifndef tReconnector_h
#define tReconnector_h 1

#include "unsorted/tConnector.h"

#include "unsorted/fn_004832b3_elem.h"

class tReconnector : public tConnector
{
public:
	tReconnector();
	virtual ~tReconnector();
	virtual void fn_00671900( unsigned long a, long b );
	virtual void fn_006719e0( unsigned long a );

	// HYPOTHESIS: the object connected; 0x00671880 compares it with its argument and stores it,
	// and 0x00671900 calls its second virtual function, tConnector's 0x00671820.
	tConnector *m28;
	// The destructor (0x0049640b, 0x004b422c) ends it with the tree destructor 0x004832b3.
	std::set<fn_004832b3_elem> m2c;
};
// The set at +0x2c is 0x14 bytes. 0x004b422c's class holds a tReconnector at +0x6c and its next
// member at +0xac.
typedef char tReconnector_size_is_0x40[ sizeof( tReconnector ) == 0x40 ? 1 : -1 ];

// The original inlines this into its owners' destructors (0x0049640b); 0x0047f906 is the
// out-of-line copy.
// MATCH-ONLY: unsorted/tReconnector_0047F906.cpp, which claims that copy, leaves this one out.
#ifndef TRECONNECTOR_DESTRUCTOR_IN_UNIT
inline tReconnector::~tReconnector()
{
}
#endif

#endif
