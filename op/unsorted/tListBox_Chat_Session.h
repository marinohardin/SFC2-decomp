//	tListBox_Chat_Session.h: tListBox_Chat and tListBox_Chat_Session, list boxes of chat.
// Evidence:  class (RTTI, vftables 0x007a1c0c and 0x007a1d18; original file unknown)

#ifndef tListBox_Chat_Session_h
#define tListBox_Chat_Session_h 1

#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: tListBox_Chat derives from tListBox_Base and adds the slot at +0x104; its vftable
// has the size of tListBox_BigChat's.
class tListBox_Chat : public tListBox_Base
{
public:
	// HYPOTHESIS: inline; the factories in unsorted/fn_004BE000.cpp expand it.
	tListBox_Chat() { vfunction50( true ); }
	virtual void vfunction66();
};

class tListBox_Chat_Session : public tListBox_Chat
{
};

#endif	// tListBox_Chat_Session_h
