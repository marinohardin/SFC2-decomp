//	tConnectEvent.h: tConnectEvent (RTTI, type descriptor 0x00854cb0, vtable 0x007a5164), based
//	on tConnector. Its vtable overrides only the destructor's slot (scalar deleting destructor
//	0x004cae31); slots 1 and 2 are tConnector's (0x00671820, 0x00401038). Its destructor
//	(0x004cae26) stores the vtable and calls tConnector's, so it adds no member with a destructor;
//	tSFCAppConnector's (0x004cae98) expands it, and stores this vtable there, so it is written inline.

#ifndef tConnectEvent_h
#define tConnectEvent_h 1

#include "unsorted/tConnector.h"

class tConnectEvent : public tConnector
{
public:
	virtual ~tConnectEvent();

	// HYPOTHESIS: the word between tConnector's 0x28 bytes and tSFCAppConnector's map at +0x2c;
	// which of the two classes holds it is not known.
	int m28;
};
typedef char tConnectEvent_size_is_0x2c[ sizeof( tConnectEvent ) == 0x2c ? 1 : -1 ];

// FUNCTION: STARFLEETOP 0x004cae31
// FUNCTION: STARFLEETOP 0x004cae26
inline tConnectEvent::~tConnectEvent()
{
}

#endif
