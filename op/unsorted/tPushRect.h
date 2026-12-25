//	tPushRect.h: name from the RTTI; original file unknown.

#ifndef tPushRect_h
#define tPushRect_h 1

#include "unsorted/tPushBtnBase.h"

// HYPOTHESIS: tPushRect (RTTI) adds nothing its destructor has to release.
class tPushRect : public tPushBtnBase
{
public:
	virtual ~tPushRect();
	virtual void vfunction37( tAsset *asset );	// 0x006865c0
};

#endif	// tPushRect_h
