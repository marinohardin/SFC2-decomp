//	tPushToggle.h: tPushToggle, the button that stays down until pressed again.
// Evidence:  class (RTTI: tPushToggle is a tValueBtn; vftable 0x007a4084, and 0x007a4078 for the
// tVisNotifiee part at +0x110; constructor 0x004c8f4e, destructor 0x004c8fcd, deleting destructor
// 0x004c8fb1; original file unknown). Object size 0x184 (the factory at 0x004c8f19 allocates it).

#ifndef tPushToggle_h
#define tPushToggle_h 1

#include "unsorted/tValueBtn.h"
#include "unsorted/tPushBtnBase.h"

// HYPOTHESIS: tPushBtn (RTTI: type descriptor 0x008539b0, derives from tPushBtnBase) fills the
// space up to +0x178, where the members tScrollBarButton's constructor sets begin. 0x004c7cf2,
// which the symbol table names tPushBtn::~tPushBtn, is the base constructor that constructor
// calls: it constructs the base and the member at +0x140, stores the vftables and returns this.
// It is declared here, beside the other push button, because tVarButtonGroup (0x004becea) casts
// to it as well as the scroll bar buttons deriving from it.
class tPushBtn : public tPushBtnBase
{
public:
	tPushBtn();
	virtual ~tPushBtn();
	// 0x006863b0 (ret 4): the override of tControl's slot 37; tSFCPushBtn's (0x004cc6ea) calls it.
	virtual void vfunction37( tAsset *asset );
	virtual void vfunction42();	// 0x004c7e35

	tSpriteCntl field_140;
};

#include "unsorted/fn_005298A6.h"

// HYPOTHESIS: the type of the 8-byte member at +0x17c. The constructor builds it with 0x005298a6
// (which only returns this) and the destructor destroys it with 0x004cc845; neither the exe nor
// the SDK names it, and its contents are unknown.
// The implicit constructor inlines to the base's, 0x005298a6.
class fn_004cc845_Member : public fn_005298a6_Object
{
public:
	~fn_004cc845_Member();
	// HYPOTHESIS: draws on the surface; tPushToggle::vfunction8 (0x004c91b0) passes its own
	// surface, the area, its rectangle and its state (tControl +0x70).
	void fn_004cca05( tSurface *surface, const tRect *area, const tRect *rect, int state );
	// HYPOTHESIS: sets the text; tDisableToggle::vfunction48 (0x004c9592) calls it on its member
	// at +0x1e4 with 0, 8 and its tString at +0x1b8.
	void fn_004cc96a( int param_1, int param_2, tString *text );
	// HYPOTHESIS: sets the member up from a text; tDisableToggle::vfunction37 (0x004c9429) passes
	// the asset's short at +0xdc (zero-extended) and word at +0xd8, the text and the count of its
	// images.
	void fn_004cc85e( int param_1, int param_2, char *text, int count );
};

// Its overrides (vfunction8 0x004c91b0, vfunction37 0x004c90c9, vfunction39 0x004c8f9e,
// vfunction42 0x004c9015, vfunction43 0x004c9095, vfunction47 0x004c8f92) are of slots that
// tValueBtn.h does not declare yet (tButton is declared on tVisObject, not on tControl).
class tPushToggle : public tValueBtn
{
public:
	tPushToggle();	// 0x004c8f4e
	virtual ~tPushToggle();	// 0x004c8fcd
	virtual void vfunction8( const tRect *area );	// 0x004c91b0
	virtual void vfunction37( tAsset *asset );	// 0x004c90c9
	virtual void vfunction42();	// 0x004c9015
	// 0x004c9095 (slot 42 of 0x007a4084); tFlashPToggle's override (0x004c928c) calls it directly.
	virtual void vfunction43( tPoint pt );
	void fn_004c8f92();
	void fn_004c8f9e();

	fn_004cc845_Member field_17c;
};

typedef char tPushToggle_size_is_0x184[ sizeof( tPushToggle ) == 0x184 ? 1 : -1 ];

#endif	// tPushToggle_h
