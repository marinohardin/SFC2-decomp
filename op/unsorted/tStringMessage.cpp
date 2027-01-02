//	tStringMessage.cpp: tStringMessage, a line of text in a message log.

#define TSTRINGMESSAGE_ON_TLOGMESSAGE 1	// MATCH-ONLY: see the header
#include "unsorted/tStringMessage.h"

// FUNCTION: STARFLEETOP 0x0060cdbd
tStringMessage::tStringMessage(int kind, tString &text)
{
    field_0C = kind;
    m_14 = text;
}

// FUNCTION: STARFLEETOP 0x0060cdff ??_GtStringMessage@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x0060ce1b ??1tStringMessage@@UAE@XZ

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
