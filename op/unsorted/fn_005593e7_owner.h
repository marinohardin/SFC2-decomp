//	unsorted/fn_005593e7_owner.h
//
//	The placeholder class on which unsorted/fn_005593E7.cpp claims 0x005593e7.
//
#if !defined( fn_005593e7_owner_h )
#define fn_005593e7_owner_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0x18. The names are placeholders.
class fn_005593e7_owner
{
public:
	nDatabase::tID fn_005593e7() const;

	char m_00[0x18];
	nDatabase::tID m_18;
};

#endif
