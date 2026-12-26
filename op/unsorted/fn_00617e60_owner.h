#ifndef UNSORTED_FN_00617E60_OWNER_H
#define UNSORTED_FN_00617E60_OWNER_H

#include <windows.h>
#include <list>

// HYPOTHESIS: a block handed to 0x006184f0: the owner's +0xd8 twice, the data size, the data.
struct fn_00617e60_Block
{
	long f0;
	long f4;
	unsigned long fSize;
	char fData[4];
};

// HYPOTHESIS: the owner is not known; 0x006184f0 is a member of it, and keeps the blocks in the
// list at +0xb0 under the critical section at +0x168.
class fn_00617e60_owner
{
public:
	void fn_00617e60( const void* pData, unsigned long size );
	void fn_006184f0( fn_00617e60_Block* pBlock );
	void fn_00618560();
	char fPad[0xb0];
	std::list< fn_00617e60_Block* > fB0;
	char fPadBC[0x1c];
	long fD8;
	char fPadDC[0x8c];
	CRITICAL_SECTION f168;
};

#endif
