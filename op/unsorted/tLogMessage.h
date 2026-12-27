//	tLogMessage.h: tLogMessage, a message in a message log and the base of tStringMessage.
// Evidence:  class (RTTI; original file unknown)

#ifndef tLogMessage_h
#define tLogMessage_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: member names are not known; +0x4 and +0x8 behave as the links of a doubly linked
// list (the destructor takes the message out of it).
class tLogMessage
{
public:
	tLogMessage();
	virtual ~tLogMessage();

	tLogMessage *field_04;
	tLogMessage *field_08;
	int field_0C;
	int field_10;
	tString field_14;
};

#endif	// tLogMessage_h
