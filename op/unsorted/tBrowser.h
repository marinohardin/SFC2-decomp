//	tBrowser.h: tBrowser, the visual object that shows a help page.
// Evidence:  class (RTTI: tBrowser is a tVisObject, tObjBase; vftable 0x007b8730; constructor
// 0x0068af90, destructor 0x0068b050; derived class tHelpWinMgr_SFC::tMyBrowser; original file
// unknown). Object size 0xb4: tHelpWinMgr_SFC::tFrame's constructor (0x004c56d1) allocates a
// tMyBrowser of 0xb4 bytes and sets only its vftable after tBrowser's constructor.

#ifndef tBrowser_h
#define tBrowser_h 1

#include <vector>
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tVisObject.h"

class fn_0068d830_Item;	// unsorted/tHtmlParser.h

// HYPOTHESIS: an element of the browser's vector at +0xa4: 0x0068b050 steps by 0x28 bytes and
// destroys each through slot 0 of its vftable. A tString has that size and slot; nothing else
// says that it is one.
class c_tBrowser_FieldA4
{
public:
	virtual ~c_tBrowser_FieldA4();

	char pad_04[0x28 - 0x04];
};

class tBrowser : public tVisObject
{
public:
	tBrowser();	// 0x0068af90
	virtual ~tBrowser();	// 0x0068b050
	// MATCH-ONLY: the deleting destructor, written out in its unit.
	tBrowser *scalar_deleting_destructor( unsigned char flags );
	// 0x0068b320: draws the page when its rectangle meets the area given.
	virtual void vfunction8( const tRect *area );
	// 0x0068b860: sets the rectangle, parses the page into an item and takes it.
	virtual void vfunction9( short left, short top, short right, short bottom );
	// 0x0068b140: takes the size, the type and the page's name from a tBrowserAsset and loads the page.
	virtual void vfunction37( tAsset *asset );
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void vfunction41();	// HYPOTHESIS: 0x0068b120, claimed as fn_0068b120 below
	// HYPOTHESIS: 0x0068b920: takes the path of the page loaded; 0x0068b3d0 passes it by value.
	virtual void vfunction42( tPath path );
	// HYPOTHESIS: 0x00726ca0, a body shared with other classes; 0x0068b920 hands it the string
	// that fn_0068ae30 made of the path.
	virtual void vfunction43( tString &s );
#ifdef TBROWSER_SLOT_44	// MATCH-ONLY: only the unit of 0x0068b8a0 calls it
	virtual void vfunction44( void *value );	// HYPOTHESIS: the slot after vfunction43
#endif
	void fn_0068b9c0( tString &anchor );	// HYPOTHESIS: goes to the anchor named after the page's "#"
	// 0x0068b200: an event of type 4 over a link of the page loads the link's target.
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	void fn_0068b120();	// drops the parsed page; HYPOTHESIS: a vftable slot not declared here
	virtual void vfunction24( const tString &s );	// 0x004c5744: assigns the string to field_68

	int field_64;	// HYPOTHESIS: the type; the constructor clears it
	// HYPOTHESIS: the page's name: slot 24 (0x004c5744) assigns the string it is
	// given to it.
	tString field_68;
	fn_0068d830_Item *field_90;	// HYPOTHESIS: the parsed page, which the browser owns (0x004c5615)
	tDir field_94;	// HYPOTHESIS: the directory of the page
	std::vector<c_tBrowser_FieldA4> field_a4;
};

typedef char tBrowser_size_is_0xb4[ sizeof( tBrowser ) == 0xb4 ? 1 : -1 ];

#endif	// tBrowser_h
