//	fn_005b77ce_owner.h: the object whose grid of map hexes 0x005b779f and 0x005b77ce read.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_005b77ce_owner_h
#define fn_005b77ce_owner_h 1

#include <vector>
#include "Common/Thread/Optex.h"
#include "unsorted/tMetaMapHex.h"

// HYPOTHESIS: the owner is unknown; a grid of tMetaMapHex in a vector at +0x30, rows of m_40 hexes, guarded by the optex at +0x18; returns the hex of a column and a row.
class fn_005b77ce_owner
{
public:
	tMetaMapHex fn_005b779f(const tHexPoint & point);
	tMetaMapHex fn_005b77ce(int col, int row);

	char	pad00[0x18];
	tOptex	m_18;
	char	pad2c[0x4];
	std::vector< tMetaMapHex >	m_30;
	int	m_40;
};

#endif // fn_005b77ce_owner_h
