//	fn_0053f22f_owner.h
//
//	The functions of this class are in unsorted/fn_0053F000.cpp.
//
#if !defined( fn_0053f22f_owner_h )
#define fn_0053f22f_owner_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known; the body copies a
// tID held at 0x48 into the return slot. The class and the member names are placeholders.
class fn_0053f22f_owner
{
public:
	// 0x0053f22f is tPreparedMissions's (0x0056d9d3 queries on it); it reads m_48 through a cast.
	void fn_0053f281( nDatabase::tID id );

	char m_00[0x48];
	nDatabase::tID m_48;
};

#endif
