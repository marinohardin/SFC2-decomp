#include "unsorted/tNetMsg_kCreateDirect.h"

extern char g_0083d06c[];

// HYPOTHESIS: returns the address of a static descriptor of the message class
// FUNCTION: STARFLEETOP 0x004197b3
const tNetMsg::tMapItem *tNetMsg_kCreateDirect::mGetMap(void) const
{
	return (const tNetMsg::tMapItem *)g_0083d06c;
}

#include "unsorted/tPhaserBank.h"

// HYPOTHESIS: sorts the recovery timers of the banks into ascending order.
// FUNCTION: STARFLEETOP 0x004e340e
void tPhaserBank::fn_004e340e()
{
	int n = vfunction106();
	for( int i = 0; i < n; i++ )
	{
		for( int j = i + 1; j < n; j++ )
		{
			if( field_470[i] > field_470[j] )
				fn_004d871f( &field_470[i], &field_470[j] );
		}
	}
}
