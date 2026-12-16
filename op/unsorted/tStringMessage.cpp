//	tStringMessage.cpp: tStringMessage, a line of text in a message log.

#include "unsorted/tStringMessage.h"

// FUNCTION: STARFLEETOP 0x0060ce20
void tStringMessage::vfunction4(void *aStream, unsigned aMode)
{
    fn_0040eba7(&m_14, *(tSFCStream *)aStream, aMode, "fMessageText");
}

// FUNCTION: STARFLEETOP 0x0060ce3c
tString &tStringMessage::vfunction1()
{
    return m_14;
}
