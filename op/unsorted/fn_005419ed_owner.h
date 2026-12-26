//	fn_005419ed_owner.h: the class 0x005419ed is claimed on, shared by the units that call it.

#if !defined( fn_005419ed_owner_h )
#define fn_005419ed_owner_h

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0xc. The names are placeholders.
class fn_005419ed_owner
{
public:
	nDatabase::tID fn_005419ed() const;

	char m_00[0xc];
	nDatabase::tID m_0c;
};

#endif
