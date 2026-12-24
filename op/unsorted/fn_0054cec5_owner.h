//	fn_0054cec5_owner.h
//
#if !defined( fn_0054cec5_owner_h )
#define fn_0054cec5_owner_h

#include "Common/Database/DatabaseObject.h"

// HYPOTHESIS: the class is unknown; it is a database object whose own members start at +0x48
// (0x0054cec5 is its assignment operator).
class fn_0054cec5_owner : public nDatabase::tDatabaseObject
{
public:
	fn_0054cec5_owner& fn_0054cec5( const fn_0054cec5_owner& other );

	int field_48;
	int field_4c;
	char field_50;
};

#endif
