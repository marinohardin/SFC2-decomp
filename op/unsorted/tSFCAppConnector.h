//	tSFCAppConnector.h: tSFCAppConnector (RTTI, type descriptor 0x00854c90, vtable 0x007a5154),
//	based on tConnectEvent and through it tConnector. Its vtable overrides only the destructor's
//	slot (scalar deleting destructor 0x004cae77); slots 1 and 2 are tConnector's (0x00671820,
//	0x00401038), so the class adds no virtual. Constructor 0x004cadaa, destructor 0x004cae98.

#ifndef tSFCAppConnector_h
#define tSFCAppConnector_h 1

#include "unsorted/tConnectEvent.h"

class tSFCAppConnector : public tConnectEvent
{
public:
	tSFCAppConnector();
	virtual ~tSFCAppConnector();
	// HYPOTHESIS: called on this by the destructor (0x004cae98) and on the global 0x009254f8.
	void fn_004cb12a();

	// HYPOTHESIS: the class's own members are not recovered. Both the constructor and the
	// destructor set up an exception frame, so it may hold a member with a destructor; the
	// class recovery estimates the same size as tConnectEvent's.
};
// HYPOTHESIS: 0x44 bytes, the class recovery's estimate.
typedef char tSFCAppConnector_size_is_0x44[ sizeof( tSFCAppConnector ) == 0x44 ? 1 : -1 ];

#endif
