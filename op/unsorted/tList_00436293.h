//	tList_00436293.h: the list whose head removal is at STARFLEETOP 0x00436293.

#ifndef tList_00436293_h
#define tList_00436293_h 1

#include "Common/BaseTypes.h"

// HYPOTHESIS: a singly linked list whose nodes have a virtual destructor and their link at
// +0x08; neither class is named by the exe.
class tNode_00436293
{
public:
	virtual ~tNode_00436293();

	int32u			f_04;
	tNode_00436293	*fNext;		// +0x08
};

class tList_00436293
{
public:
	void	FUN_00436293();

	int32u			f_00;
	tNode_00436293	*fHead;		// +0x04
	tNode_00436293	*fTail;		// +0x08
};

#endif	// tList_00436293_h
