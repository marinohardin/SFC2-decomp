//	tStringMessage.h: tStringMessage, a line of text in a message log.
// Evidence:  class (RTTI: base tLogMessage, vftable 0x007b6464; original file unknown)

#ifndef tStringMessage_h
#define tStringMessage_h 1

#include "Tiger/tstring.h"

class tSFCStream;

// Archives a string under its field name (unsorted/fn_0040D63F.cpp).
void fn_0040eba7(tString *value, tSFCStream &buf, unsigned char flags, char *name);

// HYPOTHESIS: a node of a singly linked list, next at +0x04; deleting a node unlinks it, so
// C_00c3a80c::fn_0060c486 empties the list. Slot 1 returns the node's text (0x0060c51d). It
// stands for tLogMessage, the base RTTI gives, declared in unsorted/tLogMessage.h.
#ifdef TSTRINGMESSAGE_ON_TLOGMESSAGE
// MATCH-ONLY: tStringMessage.cpp alone sets the switch. The constructor calls tLogMessage's, so
// there the node is derived from tLogMessage, whose members then stand for the node's and the
// message's.
#include "unsorted/tLogMessage.h"
#define m_14 field_14
#endif

class C_0060c486
#ifdef TSTRINGMESSAGE_ON_TLOGMESSAGE
    : public tLogMessage
#endif
{
public:
#ifndef TSTRINGMESSAGE_ON_TLOGMESSAGE
    virtual ~C_0060c486();
#endif
    virtual tString &vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    // HYPOTHESIS: the archive slot (tStringMessage's override 0x0060ce20 archives the text as
    // fMessageText); the argument types are the archive calls' (stream, mode).
    virtual void vfunction4(void *aStream, unsigned aMode);
#ifndef TSTRINGMESSAGE_ON_TLOGMESSAGE
    C_0060c486 *m_04;
    C_0060c486 *m_08;
#endif
};

// HYPOTHESIS: a 0x3c-byte line of text (RTTI name); 0x0060c68a builds one with (5, entry) and
// links it as a C_0060c486. The meaning of the constructor's arguments is unknown. The vftable
// overrides slots 0, 1 and 4 (0x0060cdff, 0x0060ce3c, 0x0060ce20); slot 1 returns the text,
// tLogMessage's member at +0x14.
class tStringMessage : public C_0060c486
{
public:
    tStringMessage(int kind, int entry);
    tStringMessage(int kind, tString &text);
#ifndef TSTRINGMESSAGE_ON_TLOGMESSAGE
    // MATCH-ONLY: tStringMessage.cpp sees none: the original's destructor is the compiler's.
    virtual ~tStringMessage();
#endif
    virtual tString &vfunction1();
    virtual void vfunction4(void *aStream, unsigned aMode);
#ifndef TSTRINGMESSAGE_ON_TLOGMESSAGE
    char m_0c[8];
    tString m_14;
#endif
};

typedef char tStringMessage_size_is_0x3c[sizeof(tStringMessage) == 0x3c ? 1 : -1];

#endif	// tStringMessage_h
