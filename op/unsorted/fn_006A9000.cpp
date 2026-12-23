//	fn_006A9000.cpp: the texture slot's destructor (original file unknown).

#include <windows.h>

#include "unsorted/tD3DTexInfo.h"

// FUNCTION: STARFLEETOP 0x006a9410
tD3DTexInfo::~tD3DTexInfo()
{
	mDone();
}
