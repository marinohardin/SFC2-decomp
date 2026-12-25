//	tBrowser.h: tBrowser, the visual object that shows a help page.
// Evidence:  class (RTTI: tBrowser is a tVisObject, tObjBase; vftable 0x007b8730; constructor
// 0x0068af90, destructor 0x0068b050; derived class tHelpWinMgr_SFC::tMyBrowser; original file
// unknown). Object size 0xb4: tHelpWinMgr_SFC::tFrame's constructor (0x004c56d1) allocates a
// tMyBrowser of 0xb4 bytes and sets only its vftable after tBrowser's constructor.

#ifndef tBrowser_h
#define tBrowser_h 1

#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"

class fn_0068d830_Item;	// unsorted/tHtmlParser.h

class tBrowser : public tVisObject
{
public:
	tBrowser();	// 0x0068af90
	virtual ~tBrowser();	// 0x0068b050
	// MATCH-ONLY: the deleting destructor, written out in its unit.
	tBrowser *scalar_deleting_destructor( unsigned char flags );
	// 0x0068b860: sets the rectangle, parses the page into an item and takes it.
	virtual void vfunction9( short left, short top, short right, short bottom );
	void fn_0068b120();	// drops the parsed page; HYPOTHESIS: a vftable slot not declared here
	virtual void vfunction24( const tString &s );	// 0x004c5744: assigns the string to field_68

	unsigned char field_64[ 0x68 - 0x64 ];
	// HYPOTHESIS: the page's name: slot 24 (0x004c5744) assigns the string it is
	// given to it.
	tString field_68;
	fn_0068d830_Item *field_90;	// HYPOTHESIS: the parsed page, which the browser owns (0x004c5615)
	unsigned char field_94[ 0xb4 - 0x94 ];
};

typedef char tBrowser_size_is_0xb4[ sizeof( tBrowser ) == 0xb4 ? 1 : -1 ];

#endif	// tBrowser_h
