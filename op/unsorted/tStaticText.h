//	tStaticText.h: tStaticText, a text shown on the screen.
// Evidence:  class (RTTI: type descriptor 0x00883608, vftable 0x007b8674; original file unknown)

#ifndef tStaticText_h
#define tStaticText_h 1

#include "unsorted/tVisStateObject.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee
#include "unsorted/fn_0068a440_Object.h"

class tAsset;

// HYPOTHESIS: a tVisStateObject and, at +0x70, a tVisNotifiee. Only the members the functions
// written so far need. The size is the one 0x00686220 allocates.
class tStaticText : public tVisStateObject, public tVisNotifiee
{
public:
	tStaticText();	// 0x0068a840
	virtual ~tStaticText();
	tStaticText *scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: a virtual of the class, as tSFCStatic's vfunction43 (0x004cc59e): the value of the
	// notifier the text follows, as a string.
	tString fn_0068a920();
	// 0x0068aa30: the notification of the tVisNotifiee part (this at +0x70).
	virtual void vfunction1( long param_1 );
	virtual void vfunction8( const tRect *area );
	virtual void vfunction24( const tString &s );
	virtual void vfunction37( tAsset *asset );
	// HYPOTHESIS: takes the text to show, with its font and colours (a tStaticTextAsset's +0x60).
	void fn_0068ab30( const fn_0068a440_Object &text );
	bool fn_0068acf0( tString text );	// returns true always

	int field_A0;
	int field_A4;
	unsigned int field_A8;	// HYPOTHESIS: a colour
	tString field_AC;	// HYPOTHESIS: the text shown
	fn_0068a440_Object field_D4;	// draws the text
};

typedef char tStaticText_size_is_0x110[ sizeof( tStaticText ) == 0x110 ? 1 : -1 ];

#endif	// tStaticText_h
