//	tSFCAppConnector.h: tSFCAppConnector (RTTI, type descriptor 0x00854c90, vtable 0x007a5154),
//	based on tConnectEvent and through it tConnector. Its vtable overrides only the destructor's
//	slot (scalar deleting destructor 0x004cae77); slots 1 and 2 are tConnector's (0x00671820,
//	0x00401038), so the class adds no virtual. Constructor 0x004cadaa, destructor 0x004cae98.

#ifndef tSFCAppConnector_h
#define tSFCAppConnector_h 1

#include "unsorted/fn_004cb97e_tree.h"
#include "unsorted/tConnectEvent.h"

// HYPOTHESIS: the map of visual objects by control id, in the library's tree layout; its
// functions are claimed on fn_004cb97e_tree and fn_004cb62a_map.
struct c_tSFCAppConnector_Field2C
{
	~c_tSFCAppConnector_Field2C() { ( (fn_004cb97e_tree*)this )->fn_004cb653(); }

	char pad_00[ 4 ];
	void* m_head;
	void* m_nil;
	bool m_multi;
	unsigned int m_size;
};

class tSFCAppConnector : public tConnectEvent
{
public:
	tSFCAppConnector();
	virtual ~tSFCAppConnector();

	// HYPOTHESIS: the object at 0x009254f8 is one; its other functions are claimed on
	// fn_004bf6b9_owner, which describes the same layout.
	c_tSFCAppConnector_Field2C m2c;
	unsigned char m40;	// set once m41 is read
	unsigned char m41;	// the setting "UIDebug"
};
// HYPOTHESIS: 0x44 bytes, the class recovery's estimate.
typedef char tSFCAppConnector_size_is_0x44[ sizeof( tSFCAppConnector ) == 0x44 ? 1 : -1 ];

#endif
