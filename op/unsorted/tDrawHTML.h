//	tDrawHTML.h: name from the RTTI; original file unknown.

#ifndef tDrawHTML_h
#define tDrawHTML_h 1

#include <vector>
#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"	// tRect, tPoint
#include "unsorted/tTextLine.h"	// fn_0068bb30_Flags, fn_0068bb30_State
#include "unsorted/tHtmlParser.h"	// fn_00690a60_Value

// HYPOTHESIS: an element of the vector at +0x1c, 0x54 bytes: two strings and a byte (0x0068e3f0
// stores one) that the destructor does not touch.
struct fn_0068ef40_Element
{
	tString	field_00;
	tString	field_28;
	char	field_50;

	fn_0068ef40_Element() {}
	// HYPOTHESIS: copies the two strings only, as its expansion in _Construct (0x0068f390) does.
	fn_0068ef40_Element( const fn_0068ef40_Element &other )
	{
		field_00 = other.field_00;
		field_28 = other.field_28;
	}
};

struct fn_0068ef40_Allocator : public std::allocator<tString>
{
};

// HYPOTHESIS: the layout is what the constructor (0x0068d680) sets and the destructor (0x0068ef40)
// destroys. The class is by its use the parsed page that unsorted/tHtmlParser.h declares as
// fn_0068d830_Item.
class tDrawHTML
{
public:
	tDrawHTML();	// 0x0068d680
	virtual ~tDrawHTML();
	tDrawHTML *fn_0068ef20( unsigned char flags );
	void fn_0068d800();	// HYPOTHESIS: empties the page; the destructor calls it first
	// HYPOTHESIS: says whether a new line is wanted: not after an empty one that follows a break.
	bool fn_0068d880();
	void fn_0068d900();	// HYPOTHESIS: starts a new text line with the page's settings
	// HYPOTHESIS: starts a new line when forced or wanted.
	void fn_0068db40( bool force );
	void fn_0068db60();	// HYPOTHESIS: ends the current line and adds a paragraph break
	void fn_0068e030();	// HYPOTHESIS: adds a ruler as wide as the page
	// HYPOTHESIS: the five change the margins of the lines that follow; each returns the settings.
	fn_0068bb30_Flags *fn_0068ded0();
	fn_0068bb30_Flags *fn_0068df00();
	fn_0068bb30_Flags *fn_0068df30();
	fn_0068bb30_Flags *fn_0068df70();
	fn_0068bb30_Flags *fn_0068dfb0();
	// HYPOTHESIS: a list item: a new line that takes the number at +0x9a, stepped when in use.
	fn_0068bb30_Flags *fn_0068dff0();

	std::vector<tHTMLLine*>	field_04;
	tRect	field_14;	// HYPOTHESIS: the page's area, 250 by 100 at first
	std::vector<fn_0068ef40_Element>	field_1c;
	short	field_2c;	// HYPOTHESIS: the open link, which each new segment takes
	tString	field_30;
	tString	field_58;
	int	field_80;	// HYPOTHESIS: the constructor leaves it alone
	fn_0068bb30_Flags	field_84;
	fn_0068bb30_State	field_8c;	// HYPOTHESIS: the current font and colours
	tPoint	field_98;
	fn_00690a60_Value	field_9c;	// HYPOTHESIS: a colour, as field_a4; the HTML parser copies both
	unsigned int	field_a0;	// HYPOTHESIS: the constructor leaves it alone
	fn_00690a60_Value	field_a4;
	int	field_a8;
	// MATCH-ONLY: the allocator gives this speed-built vector's members a name of their own; the string
	// vector's destructor at 0x00424ee1 is the game's, built for size.
	std::vector<tString, fn_0068ef40_Allocator>	field_ac;
};

#endif	// tDrawHTML_h
