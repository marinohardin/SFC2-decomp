//	fn_005af139_object.h
//
//	The class whose destructor is 0x005af139, in unsorted/fn_005AF000.cpp.
//
#if !defined( fn_005af139_object_h )
#define fn_005af139_object_h

#include "Common/Database/DatabaseID.h"
#include <utility>
#include <vector>

// HYPOTHESIS: two nested pairs ending in a vector of database IDs (~vector<tID> is 0x0053d691);
// the implicit pair assignment and copy give the original's code. The owning class is not identified.
class fn_005af139_object
{
public:
	~fn_005af139_object();

	std::pair< int, std::pair< int, std::vector< nDatabase::tID > > > field_00;
};

#endif
