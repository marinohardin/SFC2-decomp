// Unit:      unsorted/tNetMsg.cpp
// Functions: 0x00434cff to 0x00434d0e, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Source/network/NetMsgClass.h"

// FUNCTION: STARFLEETOP 0x00434cff
unsigned int tNetMsg::mStreamTo(unsigned char *pStreamBuffer)
{
	return mStream(pStreamBuffer, 1, this);
}

// FUNCTION: STARFLEETOP 0x00434d0e
unsigned int tNetMsg::mStreamFrom(const unsigned char *pStreamBuffer)
{
	return mStream(pStreamBuffer, 0, this);
}
