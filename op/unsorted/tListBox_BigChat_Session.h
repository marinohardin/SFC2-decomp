//	tListBox_BigChat_Session.h: tListBox_BigChat and tListBox_BigChat_Session, list boxes of chat.
//	Moved from unsorted/tListBox_BigChat_Session.cpp so unsorted/fn_004BE000.cpp can read them.

#ifndef tListBox_BigChat_Session_h
#define tListBox_BigChat_Session_h 1

#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: tListBox_BigChat (vftable 0x007a19f4) derives from tListBox_Base and adds the slot
// at +0x104; its vftable has the size of tListBox_News's.
class tListBox_BigChat : public tListBox_Base
{
public:
	// HYPOTHESIS: inline; the factories in unsorted/fn_004BE000.cpp expand it.
	tListBox_BigChat() { vfunction50( true ); }
	virtual void vfunction66();
};

class tListBox_BigChat_Session : public tListBox_BigChat
{
public:
	virtual bool vfunction44( c_tListBox_Base_DrawItem *draw );
	virtual void vfunction66();
};

#endif	// tListBox_BigChat_Session_h
