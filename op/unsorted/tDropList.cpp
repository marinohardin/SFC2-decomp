//	tDropList.cpp: tDropList, the drop-down list control.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include "unsorted/tDropList.h"
#include "unsorted/c_0046aa10_msg.h"
#include "unsorted/tDropListData.h"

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

// FUNCTION: STARFLEETOP 0x004c1e05
void tDropList::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 2:
		vfunction15( 1 );
		break;
	case 1:
		vfunction15( 0 );
		// falls through
	case 6:
		{
			vfunction42();
			tDropListData *data = dynamic_cast<tDropListData *>( field_0x4 );
			if ( data )
				field_1b0 = data->m18.field_10;
			if ( field_18c )
				fn_004c1d76();
		}
		// falls through
	case 3:
		{
			vfunction42();
			tDropListData *data = dynamic_cast<tDropListData *>( field_0x4 );
			if ( data )
			{
				if ( field_1a0 != data->m18.field_0 )
				{
					field_1a0 = data->m18.field_0;
					fn_0045f4c2();
				}
				field_1a4 = data->m18.field_4;
				field_1a8 = data->m18.field_8;
				field_1ac = data->m18.field_c;
			}
		}
		break;
	}
}
