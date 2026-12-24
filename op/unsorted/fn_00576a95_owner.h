//	fn_00576a95_owner.h: the element assignment at 0x00576a95, as its callers name it.

#ifndef fn_00576a95_owner_h
#define fn_00576a95_owner_h 1

#include "Common/Database/FileDatabaseMgr.h"

// HYPOTHESIS: 0x00576a95 is the assignment of tDatabaseInfo (it returns this); the class is
// kept under its placeholder name.
struct fn_00576a95_owner
{
	fn_00576a95_owner& fn_00576a95(const nDatabase::tFileDatabaseMgr::tDatabaseInfo& _X);
};

#endif
