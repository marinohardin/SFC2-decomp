#include "unsorted/tListBox_News.h"

// HYPOTHESIS: the number of items the news list is filled up to.
extern unsigned int g_0091f8b8;

// FUNCTION: STARFLEETOP 0x004bd2f0
void tListBox_News_Session::vfunction66()
{
	if ( field_6C != g_0091f8b8 && field_6C < g_0091f8b8 )
	{
		unsigned int n = g_0091f8b8 - field_6C;
		do
		{
			vfunction55( 0, -1, 0, -1 );
			n--;
		}
		while ( n != 0 );
	}
	fn_0045f4c2();
}
