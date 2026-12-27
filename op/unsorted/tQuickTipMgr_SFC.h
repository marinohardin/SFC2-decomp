//	tQuickTipMgr_SFC.h: tQuickTipMgr_SFC, the quick-tip manager, its base and the tip text it shows.
// Evidence:  class (RTTI: tQuickTipMgr_SFC is a tQuickTipMgr_Base, vftable 0x007a3c4c;
// tQuickTipMgr_Base vftable 0x007a3c64; tQuickTipMgr_SFC::tQuickTipText is a tVisObject,
// vftable 0x007a3ba8, constructor 0x004c765f; original file unknown)

#ifndef tQuickTipMgr_SFC_h
#define tQuickTipMgr_SFC_h 1

#include "unsorted/tVisObject.h"
#include "Tiger/tstring.h"


// The vftable (0x007a3c64) holds the deleting destructor (0x004c7a4e) and four _purecall slots.
// HYPOTHESIS: the signatures are read from the overrides in tQuickTipMgr_SFC.
class tQuickTipMgr_Base
{
public:
	virtual ~tQuickTipMgr_Base();
	virtual void vfunction2() = 0;
	virtual void vfunction3() = 0;
	virtual void vfunction4() = 0;
	virtual bool vfunction5( tString *text, int x, int y ) = 0;
};

// Expanded in tQuickTipMgr_SFC's destructor (0x004c7a14); unsorted/tQuickTipMgr_Base.cpp emits the
// out-of-line copy.
// FUNCTION: STARFLEETOP 0x004c7a47
inline tQuickTipMgr_Base::~tQuickTipMgr_Base()
{
}

typedef char tQuickTipMgr_Base_size_is_0x4[ sizeof( tQuickTipMgr_Base ) == 0x4 ? 1 : -1 ];

// Object size 8 (RTTI class recovery). Its vftable overrides the base's four slots (0x005d80e0,
// 0x004c79ca, 0x004c7a6b, 0x004c7a85). 0x004c7a85 creates the tip text when
// field_4 is empty (0x94 bytes, constructed with this) and keeps it there.
class tQuickTipMgr_SFC : public tQuickTipMgr_Base
{
public:
	// HYPOTHESIS: layout from the constructor (0x004c765f): a string at +0x64, a pointer to its
	// characters at +0x8c and the owning manager at +0x90.
	class tQuickTipText : public tVisObject
	{
	public:
		tQuickTipText( tQuickTipMgr_SFC *owner );
		virtual ~tQuickTipText();	// 0x004c76ce
		virtual void vfunction8( const tRect *area );
		// 0x004c7732: takes the text and places it at a point inside the screen.
		void fn_004c7732( tString *text, int x, int y );

		tString field_64;
		const unsigned short *field_8c;
		tQuickTipMgr_SFC *field_90;
	};

	tQuickTipMgr_SFC();	// 0x004c79eb
	virtual ~tQuickTipMgr_SFC();	// 0x004c7a14
	virtual void vfunction2();	// 0x005d80e0, shared: does nothing
	virtual void vfunction3();	// 0x004c79ca: hides the tip text and deletes it
	virtual void vfunction4();	// 0x004c7a6b: hides the tip text
	virtual bool vfunction5( tString *text, int x, int y );	// 0x004c7a85: shows a text at a point
	// HYPOTHESIS: 0x004c79e6 clears field_4 (this in ecx, no argument); the tip text's
	// destructor calls it on its owner.
	void fn_004c79e6();

	tQuickTipText *field_4;
};

typedef char tQuickTipMgr_SFC_size_is_0x8[ sizeof( tQuickTipMgr_SFC ) == 0x8 ? 1 : -1 ];

#endif
