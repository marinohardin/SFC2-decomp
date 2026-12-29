//	fn_005ccc03_owner.h: the owner of the vectors of maps that 0x005ccc03 looks in.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005ccc03_owner_h
#define fn_005ccc03_owner_h 1

#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005cd4b1_tree.h"
#include "unsorted/fn_005ccd8e_vector.h"

class fn_005ccea0_object;

// HYPOTHESIS: the owner is unknown; a vector of vectors of maps, guarded by the optex at +0x18.
class fn_005ccc03_owner
{
public:
	std::vector<fn_005ccea0_object*>* fn_005ccc03( unsigned int a1, unsigned char a2, long key, bool create );

	// MATCH-ONLY: the inner vector, as the library's own.
	std::vector<fn_005cd4b1_tree>& fn_Maps( unsigned int i )
		{return *(std::vector<fn_005cd4b1_tree>*)( m_04.begin() + i ); }

	char				pad00[0x4];
	fn_005ccd8e_vector	m_04;
	char				pad14[0x4];
	tOptex				m_18;
};

#endif // fn_005ccc03_owner_h
