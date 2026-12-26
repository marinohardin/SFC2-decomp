//	tTextButton.h: name and base from the exe's RTTI, vftables 0x007b80c4 and 0x007b8188.

#ifndef tTextButton_h
#define tTextButton_h 1

#include "Tiger/tstring.h"
#include "unsorted/tPushBtnBase.h"
#include "unsorted/tAsset.h"	// c_00684c00
#include "unsorted/fn_0068a440_Object.h"

class tTextButton : public tPushBtnBase
{
public:
	virtual ~tTextButton();	// 0x00687240, deleting form 0x00687220
	virtual void vfunction8( const tRect *area );	// slot 7, 0x006867f0: draws
	virtual void vfunction37( tAsset *asset );	// slot 36, 0x00686b50
	virtual bool vfunction48( const tString &text );	// slot 47, new here: 0x00686c20
	// HYPOTHESIS: takes the text with its font and colours; 0x00686b50 passes the asset's +0xb0.
	void fn_006868e0( const fn_0068a440_Object &text );

protected:
	c_00684c00 field_140;	// copied whole from the asset's +0x118 (0x00686b50)
	tRect field_170;	// 0x006867f0 moves it by the button's own corner
	// HYPOTHESIS: the class, from the size and the string it starts with; 0x006867f0 calls
	// 0x0068a7f0 on it.
	fn_0068a440_Object field_178;
	tString field_1b4;	// the text 0x00686c20 sets
};

// HYPOTHESIS: 0x1dc, the end of the last member the destructor destroys; no allocation confirms it.
typedef char tTextButton_size_is_0x1dc[ sizeof( tTextButton ) == 0x1dc ? 1 : -1 ];

#endif	// tTextButton_h
