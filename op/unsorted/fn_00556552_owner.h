//	fn_00556552_owner.h: the owner of 0x00556552, shared with the unit of 0x005a65d7.

#if !defined( fn_00556552_owner_h )
#define fn_00556552_owner_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0x28. The names are placeholders.
class fn_00556552_owner
{
public:
	nDatabase::tID fn_00556552() const;

	char m_00[0x28];
	nDatabase::tID m_28;
};

#endif
