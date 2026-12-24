//	fn_00585ccc_owner.h
//
//	The function of this class is in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585ccc_owner_h )
#define fn_00585ccc_owner_h

#include <string>
#include "Common/Thread/Optex.h"

// HYPOTHESIS: a locked accessor returning a std::string member by value.
class fn_00585ccc_owner {
public:
	std::string fn_00585ccc();
	tOptex fAccess;
	std::string fText;
};

#endif
