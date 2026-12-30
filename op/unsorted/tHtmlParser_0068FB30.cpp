// Unit:      unsorted/tHtmlParser_0068FB30.cpp
// Functions: 0x0068fb30 to 0x0068fda0, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tHtmlParser.h"

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x0068fb30 ??1tHtmlParser@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_0068fb30( tHtmlParser *p )
{
	p->tHtmlParser::~tHtmlParser();
}

// HYPOTHESIS: unclaimed callee; the parameter and return widths are those its caller uses.
unsigned short fn_0068f980( unsigned short c );

// FUNCTION: STARFLEETOP 0x0068fbf0
void tHtmlParser::dc_ResetParser()
{
	f_40 = 0;
	f_38 = 0;
	f_10 = "";
	f_0c = 0;
	f_6c = 0;
	f_92 = 0;
	f_c4 = 0;
	f_c6 = 0;
	f_c8 = 0;
	f_3c = 1;
	f_cc = 0;
	f_d0 = 0;
	f_d4 = 0;
}

// FUNCTION: STARFLEETOP 0x0068fc80
void tHtmlParser::dc_SetFontSize( unsigned char size )
{
	size = fn_0068f980( size );
	((fn_0068fc50_Bits *)&f_80)->f_b0 = size;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x0068fcc0
void tHtmlParser::dc_SetTextColor( int color )
{
	f_84 = color;
	f_40->fn_0068e7b0( &f_80 );
}

// FUNCTION: STARFLEETOP 0x0068fce0
void tHtmlParser::dc_StartHtmlTag()	// the handler of the "html" tag
{
	f_c4 = 0;
	f_c6 = 0;
	f_c8 = 0;
	f_92 = 0;
}

// HYPOTHESIS: unclaimed callee; reads a color, red in bits 16 to 23, from an attribute's text.
int fn_0068f940( char *text );

// FUNCTION: STARFLEETOP 0x0068fd00
int tHtmlParser::dc_ReadColorAttribute()
{
	tString	value;

	if ( !fn_0068f660() )
		return 0;
	fn_0068f6b0( value );
	return fn_0068f940( value.mCharStr() );
}

// FUNCTION: STARFLEETOP 0x0068fda0
// HYPOTHESIS: the body tag: its attributes set the page's colors, the rest are skipped.
void tHtmlParser::dc_ParseBodyTag()	// the handler of the "body" tag
{
	tString	name;

	while ( fn_0068f5c0( name ) )
	{
		if ( name == "bgcolor" )
		{
			unsigned int	color = dc_ReadColorAttribute();
			f_40->fn_0068fda0_SetBack( color >> 16, color >> 8, color );
		}
		else if ( name == "link" )
		{
			unsigned int	color = dc_ReadColorAttribute();
			f_40->fn_0068fda0_SetLink( color >> 16, color >> 8, color );
		}
		else if ( name == "text" )
		{
			unsigned int	color = dc_ReadColorAttribute();
			f_40->fn_0068fda0_SetText( color >> 16, color >> 8, color );
		}
		else
			fn_0068f480();
	}

	f_40->fn_0068db40( 1 );
	f_38 = 1;
	f_80 = 0x101010a;
	f_40->fn_0068e7b0( &f_80 );
	f_84 = f_40->f_a4;
	f_92 = ' ';
	f_3c |= 2;
}
