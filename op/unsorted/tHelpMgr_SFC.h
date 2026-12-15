//	tHelpMgr_SFC.h: tHelpMgr_SFC, the game's quick-tip help manager.
// Evidence:  class (RTTI; original file unknown)

#ifndef tHelpMgr_SFC_h
#define tHelpMgr_SFC_h 1

#include "unsorted/tHelpMgr_Base.h"
#include "Tiger/tgStrMgr.h"
#include "Tiger/tstring.h"

// Derives from tHelpMgr_Base (RTTI). Vtable 0x007a3780, slots in declaration order; method
// names are not known. Layout from the vtable's functions 0x004c4de4 to 0x004c51fb and
// 0x00508f68 (a body the linker shares with tNebula_GlobalExt's slot 3).
class tHelpMgr_SFC : public tHelpMgr_Base
{
public:
	virtual ~tHelpMgr_SFC();
	// Loads "assets/strings/quicktips.txt" into field_20 and reads the UIDebug switch into
	// field_8c; returns 0 when the global at 0x00925370 refuses.
	virtual unsigned char fn_004c4fbb( void );				// slot 1
	virtual void fn_004c500b( void );						// slot 2
	virtual void fn_004c4de4( void );						// slot 3
	virtual void fn_004c502a( void );						// slot 4
	virtual void fn_004c5035( void );						// slot 5
	virtual unsigned char fn_004c5040( void );				// slot 6: field_1c != 0
	virtual void fn_004c5049( void );						// slot 7
	virtual void fn_004c5080( void );						// slot 8
	virtual void fn_004c5091( unsigned char );				// slot 9: sets field_04
	virtual unsigned char fn_00508f68( void );				// slot 10: returns field_04
	virtual unsigned char fn_004c50cf( int * );				// slot 11
	virtual void fn_004c50b0( int, int, int );				// slot 12
	virtual void fn_004c51fb( const char * );				// slot 13

	unsigned char	field_04;		// +0x04 the flag slot 9 sets and slot 10 returns
	int				field_08;		// +0x08 from the message's second word (0x004c50cf)
	int				field_0c;		// +0x0c from the message's third word (0x004c50cf)
	unsigned long	field_10;		// +0x10 timeGetTime() stamps (0x004c4de4, 0x004c5049, 0x004c50cf)
	unsigned long	field_14;		// +0x14
	unsigned long	field_18;		// +0x18
	int				field_1c;		// +0x1c the item shown; nonzero while a tip is up (slot 6)
	tStrMgrCore		field_20;		// +0x20 the quick-tip strings: slot 1 calls its mDone and file loader
	tString			field_64;		// +0x64 the tip's text (0x004c4de4)
	unsigned char	field_8c;		// +0x8c the UIDebug switch (slot 1)
	tString			field_90;		// +0x90 the tip key (slots 7 and 13)
};

typedef char tHelpMgr_SFC_size_is_0xb8[sizeof(tHelpMgr_SFC) == 0xb8 ? 1 : -1];

#endif	// tHelpMgr_SFC_h
