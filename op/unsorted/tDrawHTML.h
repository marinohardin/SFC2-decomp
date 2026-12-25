//	tDrawHTML.h: name from the RTTI; original file unknown.

#ifndef tDrawHTML_h
#define tDrawHTML_h 1

#include <vector>
#include "Tiger/tstring.h"

class tHTMLLine;

// HYPOTHESIS: an element of the vector at +0x1c, 0x54 bytes: two strings and four bytes that the
// destructor does not touch.
struct fn_0068ef40_Element
{
	tString	field_00;
	tString	field_28;
	int	field_50;
};

// HYPOTHESIS: the layout is what the destructor (0x0068ef40) destroys. The class is by its use the
// parsed page that unsorted/tHtmlParser.h declares as fn_0068d830_Item.
class tDrawHTML
{
public:
	virtual ~tDrawHTML();
	tDrawHTML *fn_0068ef20( unsigned char flags );
	void fn_0068d800();	// HYPOTHESIS: empties the page; the destructor calls it first

	std::vector<tHTMLLine*>	field_04;
	char	pad_14[ 0x1c - 0x14 ];
	std::vector<fn_0068ef40_Element>	field_1c;
	char	pad_2c[ 0x30 - 0x2c ];
	tString	field_30;
	tString	field_58;
	char	pad_80[ 0xac - 0x80 ];
	std::vector<tString>	field_ac;
};

#endif	// tDrawHTML_h
