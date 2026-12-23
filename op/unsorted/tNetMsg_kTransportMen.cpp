// Unit:      unsorted/tNetMsg_kTransportMen.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#include <vector>

#include "unsorted/tTransporterHoldItem.h"

// HYPOTHESIS: only the members below are known; the base class and everything before the vector
// are not.
class tNetMsg_kTransportMen
{
public:
	// HYPOTHESIS: a member of this class; the symbol table gives none, and only the address
	// (between this class's functions) and the ECX use point here.
	int fn_00456a73(int aID);
	// HYPOTHESIS: a member of this class; the symbol table calls it tTransporterHoldItem's
	// constructor, but it takes two arguments and walks this class's vector at +0xc4. The name
	// comes from the item's constructor inlined into it.
	void fn_00456d81(int aID, int aCount);

	char pad00[0xc4];
	// HYPOTHESIS: element type, from its 20-byte size and the two dwords read.
	std::vector<tTransporterHoldItem> m_c4;
};

// FUNCTION: STARFLEETOP 0x00456a73
int tNetMsg_kTransportMen::fn_00456a73(int aID)
{
	bool found = false;
	for (std::vector<tTransporterHoldItem>::iterator it = m_c4.begin(); it != m_c4.end(); it++) {
		if (it->m_0c == aID && it->m_10 > 0)
			found = true;
	}
	return found;
}

// FUNCTION: STARFLEETOP 0x00456d81
void tNetMsg_kTransportMen::fn_00456d81(int aID, int aCount)
{
	bool found = false;
	for (std::vector<tTransporterHoldItem>::iterator it = m_c4.begin(); it != m_c4.end(); it++) {
		if (it->m_0c == aID) {
			it->m_10 += aCount;
			found = true;
		}
	}
	if (!found) {
		tTransporterHoldItem item;
		item.m_0c = aID;
		item.m_10 = aCount;
		if (aCount > 0)
			m_c4.push_back(item);
	}
}
