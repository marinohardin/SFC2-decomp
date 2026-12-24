//	tDisableToggle.h: tDisableToggle, a value button that can be disabled with a message.
// Evidence:  class (RTTI: tDisableToggle is a tValueBtn; type descriptor 0x00854a08, vftables
// 0x007a4228 and 0x007a421c for the part at +0x110; original file unknown)

#ifndef tDisableToggle_h
#define tDisableToggle_h 1

#include "Tiger/tstring.h"
#include "unsorted/tValueBtn.h"
#include "unsorted/tPushToggle.h"	// fn_004cc845_Member

class tAsset;

// HYPOTHESIS: the class 0x0068a440 builds, 0x3c bytes: a tString first, then words the
// constructor clears or sets. Neither the exe nor the SDK names it.
class fn_0068a440_Object
{
public:
	fn_0068a440_Object();	// 0x0068a440

	tString field_0;
	unsigned char field_28[ 0x3c - 0x28 ];
};

// The constructor (0x004c933b) runs tValueBtn's (0x004c178f), builds +0x17c (0x0068a440), the
// tString at +0x1b8 (0x006230d0) and the member at +0x1e4 (0x005298a6), clears +0x1e0 and stores
// both vftables. The destructor (0x004c93c0) destroys +0x1e4 (0x004cc845), +0x1b8 and +0x17c
// (both with tString's destructor 0x00623580) and runs tValueBtn's (0x004c18a1). Object size
// 0x1ec (the last member's end).
class tDisableToggle : public tValueBtn
{
public:
	tDisableToggle();	// 0x004c933b
	virtual ~tDisableToggle();	// 0x004c93c0; the deleting form is 0x004c93a4
	// 0x004c9510 (ret 4): tObjBase's slot 7 (0x0067d040) with the area, then field_1e4 draws
	// (0x004cca05) with state 0 while disabled, else the state at +0x70.
	virtual void vfunction8( const tRect *area );
	// 0x004c9429 (ret 4): casts the asset to tValueBtnAsset, holds back its text while tValueBtn's
	// slot 36 (0x00686c60) loads it, then sets field_1e4 up from the text (0x004cc85e).
	virtual void vfunction37( tAsset *asset );
	// 0x004c95c3: tControl's slot 41 (0x00685bd0), then shows the image of the state from the
	// tSpriteCntl at +0x144 (its words at +0xc and +0x10), by the flags at +0x68 (0x006849d0).
	virtual void vfunction42();
	// 0x004c963b (ret 4): negates the state at +0x70, runs tValueBtn's slot 42 (0x00686ef0) with
	// the point and tells the notifier at +0x114 (its slot 1 with this and 1).
	virtual void vfunction43( tPoint pt );
	// 0x004c9592 (ret 4): copies the text into field_1b8 (0x00624690), hands it to field_1e4
	// (0x004cc96a with 0 and 8) and sets field_1e0.
	virtual void vfunction48( const tString &text );
	// 0x004c9546 (ret 4): with a text, as vfunction48 (0x00624660 assigns it); without one,
	// resets field_1e4 (0x004cc845) and clears field_1e0.
	virtual void vfunction49( const char *text );

	// 0x0068a440 builds a tString, then clears the words at +0x28, +0x30, +0x34 and the short at
	// +0x38 and sets +0x2c to 0x80000000; the destructor destroys it as a tString.
	fn_0068a440_Object field_17c;
	tString field_1b8;	// the message while disabled
	char field_1e0;	// disabled: vfunction48 and vfunction49 set it; HYPOTHESIS: a char, tested with cmp byte, 0 (not a bool)
	unsigned char field_1e1[ 3 ];	// the destructor finds the member below at +0x1e4
	fn_004cc845_Member field_1e4;
};

typedef char tDisableToggle_size_is_0x1ec[ sizeof( tDisableToggle ) == 0x1ec ? 1 : -1 ];

#endif	// tDisableToggle_h
