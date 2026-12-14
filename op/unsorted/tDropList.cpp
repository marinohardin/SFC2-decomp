//	tDropList.cpp: tDropList, the drop-down list control.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tDropList.h"
#include "unsorted/c_0046aa10_msg.h"

// FUNCTION: STARFLEETOP 0x004c1aa4
bool tDropList::vfunction31( c_tListBox_Base_Event *event )
{
	return tButton::vfunction31( event );
}

// FUNCTION: STARFLEETOP 0x004c1dcb
void tDropList::fn_004c1dcb( int value )
{
	c_0046aa10_message msg;
	msg.m_04 = value;
	msg.id = field_1a8;
	fn_0046aa2b( &msg );
	fn_004c1d76();
}
