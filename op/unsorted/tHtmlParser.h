//	tHtmlParser.h
//
//	The HTML parser, its base and the small classes it uses. Names from the exe's RTTI.
//
#if !defined( tHtmlParser_h )
#define tHtmlParser_h

#include <stack>
#include <vector>
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tVisObject.h"

class fn_0068d830_Item; class fn_0068edd0_owner; class tHTMLLine; class tCoopThread;

// HYPOTHESIS: a four-byte value at the parser's +0x84 that fn_00690a60 sets from the item at
// +0x9c. The store is followed by a reload of the item pointer, which a plain int member does
// not give; an inline assignment returning *this does, so the member is taken as a small class.
class fn_00690a60_Value
{
public:
	fn_00690a60_Value	&operator=( int value );

	int	f_00;
};

inline fn_00690a60_Value &fn_00690a60_Value::operator=( int value )
{
	f_00 = value;
	return *this;
}

// HYPOTHESIS: the alignment at the parser's +0x8c; fn_006910a0 sets it through the out-of-line
// fn_0068bb00 with the object's address in ecx, so it is taken as a small class.
class fn_0068bb00_Value
{
public:
	// HYPOTHESIS: inline, read from the store order in the parser's constructor (0x0068f9c0).
	fn_0068bb00_Value() { f_05 = 0; f_04 = 0; f_00 = 0; f_02 = 0; }
	void	fn_0068bb00( int align );

	unsigned char	f_00;
	short	f_02;
	unsigned char	f_04;
	unsigned char	f_05;
};

#include "unsorted/fn_0068ff60_Root.h"

// HYPOTHESIS: the parser's +0x80 is made of byte fields; 0x0068fc80 sets the lowest.
struct fn_0068fc50_Bits
{
	unsigned int	f_b0 : 8;
	unsigned int	f_b1 : 8;
	unsigned int	f_b2 : 16;
};

// HYPOTHESIS: the parse result returned by tHtmlParser::fn_00692620; deleted through its
// virtual destructor when the parse built no root.
class fn_0068d830_Item
{
public:
	virtual	~fn_0068d830_Item();

	void	fn_0068d830( tRect rect );
	// HYPOTHESIS: draws the page on the surface at a point, inside the area (0x0068b320); the
	// flag is bit 0 of the browser's +0x64.
	void	fn_0068d7a0( tSurface *surface, tPoint point, const tRect *area, bool flag );
	void	fn_0068db60();
	void	fn_0068db40( int a );
	// HYPOTHESIS: the arguments point into the parser at +0x80 and +0x8c (fn_00690a20).
	void	fn_0068e7b0( int *a );
	void	fn_0068e860( fn_0068bb00_Value *a, bool b );
	// HYPOTHESIS: a link target and the browser it opens in (fn_00690a60).
	void	fn_0068e3f0( tString &href, tString &browser, int c );
	void	fn_0068e8e0( tString &name );
	void	fn_0068e530();
	// HYPOTHESIS: appends one wide character to the page (fn_00691f80).
	void	fn_0068e910( unsigned short c );
	// HYPOTHESIS: the height of the laid out page (0x004c5615 adds it to a top edge).
	short	fn_0068ed20();
	// HYPOTHESIS: the height at which the anchor named sits in the page, negative when there is none.
	int	fn_0068ecd0( tString &name );
	// HYPOTHESIS: the link under a point of the page, 0 when there is none (0x0068b200).
	fn_0068edd0_owner	*fn_0068ebe0( tPoint point );
	// HYPOTHESIS: an image named by src, placed by align, looked up in dir (fn_00691530).
	void	fn_0068e560( tString &src, int align, tDir dir );
	// HYPOTHESIS: three inline members with byte parameters, read from 0x0068fda0, which loads
	// the item before it packs each color.
	void	fn_0068fda0_SetLink( unsigned char r, unsigned char g, unsigned char b ) { f_9c = 0x80000000 | r << 10 | g << 5 | b; }
	void	fn_0068fda0_SetText( unsigned char r, unsigned char g, unsigned char b ) { f_a4 = 0x80000000 | r << 10 | g << 5 | b; }
	void	fn_0068fda0_SetBack( unsigned char r, unsigned char g, unsigned char b ) { f_a8 = 0x80000000 | r << 10 | g << 5 | b; }

	// HYPOTHESIS: the page's lines; the last one is used as a tTextLine (fn_0068e560).
	std::vector<tHTMLLine*>	f_04;
	char	pad_14[0x2c - 0x14];
	// HYPOTHESIS: the open link, which each new segment takes.
	short	f_2c;
	// HYPOTHESIS: a name waiting for the next segment, which takes it and leaves it empty.
	tString	f_30;
	char	pad_58[0x9c - 0x58];
	// HYPOTHESIS: the link color, which fn_00690a60 copies into the parser at +0x84.
	int	f_9c;
	char	pad_a0[0xa4 - 0xa0];
	// HYPOTHESIS: the text color, which fn_00690de0 restores into the parser at +0x84 when a link closes.
	int	f_a4;
	// HYPOTHESIS: the page's bgcolor (0x0068fda0).
	int	f_a8;
};

// HYPOTHESIS: the layout is read from the inlined destructor in fn_0068ff60 only. The
// constructor is out of line at 0x0068f9c0.
class tHtmlParserBase
{
public:
	// Expanded in tHtmlParser's constructor (0x0068f9c0).
	tHtmlParserBase() { f_04 = 0; f_08 = 0; }
	virtual	~tHtmlParserBase();
	void*	scalar_deleting_destructor(unsigned char flags);
	// HYPOTHESIS: starts reading a wide text. The original may declare it virtual.
	void	fn_0068fae0( unsigned short *text );

	// HYPOTHESIS: the text fn_006904d0 hands to the browser it finds.
	char	*f_04;
	// HYPOTHESIS: the read position in the wide text; fn_00690900 reads and steps it.
	unsigned short	*f_08;
	int	f_0c;
};

// FUNCTION: STARFLEETOP 0x0068fad0
inline tHtmlParserBase::~tHtmlParserBase()
{
}

class tHtmlParser: public tHtmlParserBase
{
public:
	tHtmlParser();
	void *scalar_deleting_destructor( unsigned char flags );

	// HYPOTHESIS: a parser member; the constructor calls it on itself.
	void	dc_ResetParser();
	// HYPOTHESIS: unclaimed; the argument is a typeface in bits 8 to 15 (fn_00691940).
	void	fn_0068fc50( int value );
	void	dc_SetFontSize( unsigned char size );
	void	dc_SetTextColor( int color );
	void	dc_StartHtmlTag();
	// HYPOTHESIS: reads a tag's bgcolor, link and text attributes; a parser member by its use of this.
	void	dc_ParseBodyTag();
	void	fn_00690180( tString &name, fn_0068ff60_Root *root, tDir dir );
	// HYPOTHESIS: the argument is the wide text to parse (fn_006901b0 passes mWideStr()).
	fn_0068d830_Item	*fn_00692620( iBasicStringElement *text );
	// HYPOTHESIS: skips the rest of a tag, quoted values included, and its closing bracket.
	void	fn_0068f440();
	// HYPOTHESIS: reads an attribute's name; fn_0068f5c0 and fn_0068f630 pass the string to fill.
	void	fn_0068f530( tString &name );
	// HYPOTHESIS: unclaimed; fn_00692620 calls it at a '<', and fn_0068f760 at a '&'.
	void	fn_006920a0();
	bool	fn_0068f660();
	// HYPOTHESIS: reads a quoted value, from after the opening quote (fn_0068f480).
	void	fn_0068f730();
	void	fn_0068f6b0( tString &name );
	void	fn_0068f760();
	// HYPOTHESIS: reads an attribute value like fn_0068f6b0; fn_00691530 uses it for align.
	void	fn_0068f630( tString &value );
	void	fn_00690400();
	void	fn_006904d0();
	void	fn_00690900();
	void	fn_006916f0( char size, int b );
	void	fn_00691940( const tString &name );
	// Sets the text color and keeps the old value, like fn_00691940.
	void	fn_00691b70( int color );
	// HYPOTHESIS: a parser member by its use of this; no caller is written yet.
	void	fn_00691d80();
	bool	fn_0068f5c0( tString &name );
	int	fn_00691fd0();
	void	fn_0068f480();
	void	fn_006910a0( int align );
	void	fn_006909f0();
	void	fn_00691ed0();
	void	fn_00691270();
	void	fn_006912f0();
	void	fn_00691330();
	void	fn_00690a20();
	void	fn_00690a60();
	void	fn_00691360();
	void	fn_00691390();
	void	fn_006913d0();
	void	fn_00691410();
	void	fn_00691460();
	void	fn_006914a0();
	// HYPOTHESIS: a parser member; fn_006914f0 calls it with this still in ecx.
	int	dc_ReadColorAttribute();
	void	fn_006914f0();
	void	fn_00691510();
	void	fn_00691530();
	void	fn_00690de0();
	void	fn_00690e70();
	void	fn_00690fb0();
	void	fn_00690fc0();
	void	fn_00691080();
	void	fn_00691f80( unsigned short c );

	tString	f_10;
	// HYPOTHESIS: clear, fn_00691f80 drops the text.
	char	f_38;
	char	pad_39[0x3c - 0x39];
	// HYPOTHESIS: flags; fn_006904d0 clears bit 0 when it is done.
	int	f_3c;
	fn_0068d830_Item	*f_40;
	tString	f_44;
	fn_0068ff60_Root	*f_6c;
	tDir	f_70;
	// HYPOTHESIS: state fn_00690a20 hands to the item; its type is not known.
	int	f_80;
	fn_00690a60_Value	f_84;
	// HYPOTHESIS: the value fn_006914f0 takes from dc_ReadColorAttribute; its type is not known.
	int	f_88;
	// HYPOTHESIS: the current alignment; fn_00690900 passes it on unless an align attribute sets one.
	fn_0068bb00_Value	f_8c;
	unsigned short	f_92;
	std::vector<unsigned short>	f_94;
	std::vector<tCoopThread*>	f_a4;
	// HYPOTHESIS: one entry per open anchor tag, 0 for a link and 1 for a named anchor (fn_00690a60).
	// MATCH-ONLY: the element type is the one the symbol table knows the folded vector members under.
	std::stack<tCoopThread*, std::vector<tCoopThread*> >	f_b4;
	short	f_c4;
	short	f_c6;
	short	f_c8;
	char	pad_ca[0xcc - 0xca];
	// HYPOTHESIS: three values dc_ResetParser clears; their types are not known.
	int	f_cc;
	int	f_d0;
	int	f_d4;
	// HYPOTHESIS: set, fn_006904d0 does nothing.
	char	f_d8;
	char	pad_d9[0xdc - 0xd9];
};

// HYPOTHESIS: 0xdc and 0x10, the ends of the last members; no allocation confirms them.
typedef char tHtmlParser_size_is_0xdc[ sizeof( tHtmlParser ) == 0xdc ? 1 : -1 ];
typedef char tHtmlParserBase_size_is_0x10[ sizeof( tHtmlParserBase ) == 0x10 ? 1 : -1 ];

#endif
