#include "unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h"

// FUNCTION: STARFLEETOP 0x0050b866
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction8( const unsigned short* text, long param_2 )
{
	if( text )
	{
		long length = 0;
		for( const unsigned short* p = text; *p; p++ )
			length++;

		unsigned short* copy = new unsigned short[length + 1];
		if( copy )
		{
			for( long i = 0; i < length; i++ )
				copy[i] = text[i];
			copy[length] = 0;

			fn_0050b792( length, copy, param_2 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050b8c9
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction7( const char* text, long param_2 )
{
	if( text )
	{
		long length = 0;
		for( const char* p = text; *p; p++ )
			length++;

		unsigned short* copy = new unsigned short[length + 1];
		if( copy )
		{
			for( long i = 0; i < length; i++ )
				copy[i] = text[i];
			copy[length] = 0;

			fn_0050b792( length, copy, param_2 );
		}
	}
}
