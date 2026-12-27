//	fn_005f58f4_object.h: the object of 0x005f58f4, 0x005f5953, 0x005f59f7 and 0x005f5abd.
// Evidence:  calls; 0x005f6055 calls 0x005f5953 on the supply dock panel, so it is a view of
//            tMetaClientSupplyDockPanel (original name and file unknown)

#ifndef fn_005f58f4_object_h
#define fn_005f58f4_object_h 1

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"
#include "unsorted/fn_004d290d_object.h"

class tSupplyDockShipInfo;

// HYPOTHESIS: the class is not recovered; only the members used here are declared.
class fn_005f58f4_object
{
public:
	void fn_005f58f4();
	void fn_005f5953();
	void fn_005f59f7( long index );
	bool fn_005f5abd();

	int8u	field_00[0xb8];
	tOptex	field_b8;
	int8u	field_cc[0xd8 - 0xcc];
	fn_004d290d_object	field_d8;
	int8u	field_13c[0x144 - 0x13c];
	// Three ships: 0x005f5953 ends each with ~tSupplyDockShipInfo.
	tSupplyDockShipInfo**	field_144;
	int		field_148;
	int		field_14c;
	int8u	field_150[0x168 - 0x150];
	long	field_168;
};

#endif // fn_005f58f4_object_h
