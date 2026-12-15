//	tConnectEvent.h: tConnectEvent (RTTI, type descriptor 0x00854cb0, vtable 0x007a5164), based
//	on tConnector. Its vtable overrides only the destructor's slot (scalar deleting destructor
//	0x004cae31); slots 1 and 2 are tConnector's (0x00671820, 0x00401038). Its destructor
//	(0x004cae26) stores the vtable and calls tConnector's, so it adds no member with a destructor.

#ifndef tConnectEvent_h
#define tConnectEvent_h 1

#include "unsorted/tConnector.h"

class tConnectEvent : public tConnector
{
public:
	virtual ~tConnectEvent();

	// HYPOTHESIS: the members past tConnector's 0x28 bytes are not recovered; the size is the
	// class recovery's estimate.
	char m28[0x44 - 0x28];
};
// HYPOTHESIS: 0x44 bytes, the class recovery's estimate.
typedef char tConnectEvent_size_is_0x44[ sizeof( tConnectEvent ) == 0x44 ? 1 : -1 ];

#endif
