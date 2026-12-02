//	tListBox_BigChat_Session.cpp: tListBox_BigChat_Session, a list box of chat.
// Evidence:  class (RTTI, vftable 0x007a1b00; original file unknown)

#include "unsorted/tListBox_Base.h"

// HYPOTHESIS: tListBox_BigChat (vftable 0x007a19f4) derives from tListBox_Base and adds the slot
// at +0x104; its vftable has the size of tListBox_News's.
class tListBox_BigChat : public tListBox_Base
{
public:
	virtual void vfunction66();
};

class tListBox_BigChat_Session : public tListBox_BigChat
{
public:
	virtual void vfunction66();
};

// HYPOTHESIS: the number of items the list box is filled up to.
extern unsigned int g_00924f50;

// FUNCTION: STARFLEETOP 0x004bdfce
// Adds empty items until the list box holds g_00924f50 of them.
void tListBox_BigChat_Session::vfunction66()
{
	unsigned int count = field_6C;
	if( count != g_00924f50 && count < g_00924f50 )
	{
		unsigned int missing = g_00924f50 - count;
		do
		{
			vfunction55( 0, -1, 0, -1 );
		}
		while( --missing );
	}
}
