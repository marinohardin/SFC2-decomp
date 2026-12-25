//	fn_0055139d_owner.h: the owner of 0x0055139d, shared with the unit of 0x005a65d7.

#if !defined( fn_0055139d_owner_h )
#define fn_0055139d_owner_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0x18. The names are placeholders.
class fn_0055139d_owner
{
public:
	nDatabase::tID fn_0055139d() const;

	char m_00[0x18];
	nDatabase::tID m_18;
};

#endif
