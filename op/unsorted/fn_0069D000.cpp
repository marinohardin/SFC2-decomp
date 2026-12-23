#include <windows.h>
#include <string.h>
#include "dmp3d/d3d/tD3DViewMgr.h"

// FUNCTION: STARFLEETOP 0x0069d2b0
void tD3DViewMgr::mResetDataMembers()
{
	field_3c34 = 3;
	field_3c3c = 3;
	field_3c28 = 0;
	field_3c2c = 1;
	field_3c30 = 0;
	field_3c38 = 0xff000000;
	field_3c40 = 0;
	field_3c41 = 0;
	field_3c42 = 0;
	SetRect((RECT *)field_3c44, 0, 0, 0, 0);
	field_3c54 = 0;
	memset(field_3c58, 0, sizeof(field_3c58));
	memset(field_3d54, 0, sizeof(field_3d54));
	memset(field_3e50, 0, sizeof(field_3e50));
	field_3f4c = -1;
	field_3f50 = -1;
	field_3f58 = -1;
	field_3f5c = -1;
	field_3f54 = 0;
	memset(slots, 0, sizeof(slots));
	formats = 0;
	field_7f64 = 0;
	field_8004 = 0;
	field_8009 = 0;
	field_8008 = 1;
	field_800c = 0;
}
