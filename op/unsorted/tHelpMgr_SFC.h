//	tHelpMgr_SFC.h: tHelpMgr_SFC, the game's quick-tip help manager.
// Evidence:  class (RTTI: tHelpMgr_SFC is a tHelpMgr_Base; type descriptor 0x008540c8, vftable
// 0x007a3780; original file unknown)

#ifndef tHelpMgr_SFC_h
#define tHelpMgr_SFC_h 1

#include "Tiger/tgStrMgr.h"
#include "unsorted/tHelpMgr_Base.h"

// The vftable (0x007a3780) fills every slot of tHelpMgr_Base's; slot 10 is 0x00508f68, a
// function the linker shares with other classes (tNebula_GlobalExt's slot 3): it returns the
// byte at +4.
// HYPOTHESIS: the members between are not recovered; +0x20 and +0x8c from 0x004c4fbb only, +4
// from 0x00508f68 and 0x004c5091, +0x10 and +0x18 from 0x004c5049, +0x14 from 0x004c5091,
// +0x1c from 0x004c5040 and 0x004c5049, +0x90 from 0x004c5049.
class tHelpMgr_SFC : public tHelpMgr_Base
{
public:
	tHelpMgr_SFC();											// 0x004c4ce6
	virtual ~tHelpMgr_SFC();								// 0x004c4d90
	virtual unsigned char fn_004c4fbb( void );				// slot 1
	virtual void fn_004c500b( void );						// slot 2
	virtual void fn_004c4de4( void );						// slot 3
	virtual void fn_004c502a( void );						// slot 4
	virtual void fn_004c5035( void );						// slot 5
	virtual unsigned char fn_004c5040( void );				// slot 6
	virtual void fn_004c5049( void );						// slot 7
	virtual void fn_004c5080( void );						// slot 8
	virtual void fn_004c5091( unsigned char );				// slot 9
	virtual unsigned char fn_00508f68( void );				// slot 10: returns m04
	virtual unsigned char fn_004c50cf( int * );				// slot 11
	virtual void fn_004c50b0( int, int, int );				// slot 12
	virtual void fn_004c51fb( const char * );				// slot 13

	void *fn_004c51d6( void );

	unsigned char m04;
	char m05[3];
	int m08;												// HYPOTHESIS: type; from 0x004c51d6 only
	int m0c;												// HYPOTHESIS: type; from 0x004c51d6 only
	unsigned long m10;										// HYPOTHESIS: type; a timeGetTime value
	int m14;												// HYPOTHESIS: type
	int m18;												// HYPOTHESIS: type
	int m1c;												// HYPOTHESIS: type; tested against 0
	tStrMgrCore m20;
	tString m64;	// 0x004c4d90 destroys the strings at +0x90 and +0x64 before m20.
	unsigned char m8c;
	tString m90;
};

#endif	// tHelpMgr_SFC_h
