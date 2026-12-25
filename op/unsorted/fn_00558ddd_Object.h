//	fn_00558ddd_Object.h: the accessors unsorted/fn_00558D27.cpp rebuilds, shared with the unit
//	that calls them.
// Evidence:  calls (original name and file unknown)

#if !defined( fn_00558ddd_Object_h )
#define fn_00558ddd_Object_h

#include "Common/Database/DatabaseID.h"

class c_004280f1;

// HYPOTHESIS: the class of these accessors is not known. Each passes the member at +0x10 to an
// accessor that the symbol table knows under another class, so the bodies are probably folded.
class fn_00558ddd_Object
{
	public:
		c_004280f1* fn_00558ddd();
		const nDatabase::tID& fn_00558de5() const;
		void* fn_00558ded();	// HYPOTHESIS: the return type; 0x00587eac passes the result on as a map
		char* fn_00558df5();

		char m_00[0x10];
		char m_10[4];
};

#endif
