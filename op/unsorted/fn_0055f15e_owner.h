//	fn_0055f15e_owner.h: the class whose copy assignment is 0x0055f15e.

#ifndef fn_0055f15e_owner_h
#define fn_0055f15e_owner_h 1

#include "Common/Database/DatabaseObject.h"

// HYPOTHESIS: the class is not known. Its copy assignment, with the layout it reads: the database
// object, three scalars, a member that forwards to 0x00715500, and a last scalar.
class fn_0055f15e_owner : public nDatabase::tDatabaseObject
{
public:
	fn_0055f15e_owner& fn_0055f15e( const fn_0055f15e_owner& other );

	int32 field_48;
	char field_4c;
	int32 field_50;
	char field_54[0x30];
	int32 field_84;
};

#endif
