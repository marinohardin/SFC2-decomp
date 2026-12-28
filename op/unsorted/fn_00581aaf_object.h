//	fn_00581aaf_object.h: the placeholder class of 0x00581aaf, shared by unsorted/fn_00581AAF.cpp
//	and the mission server's choose mission procedure, which calls it on tTaskPrepareMatchedMission.

#if !defined( fn_00581aaf_object_h )
#define fn_00581aaf_object_h

#include "Common/BaseTypes.h"

// HYPOTHESIS: the owner is unknown; it calls two functions on its own address. The symbol table
// labels both as tID's destructor, but that symbol is 0x006fa430, so they keep their addresses.
class fn_00581aaf_object
{
public:
	void fn_00581aaf();
	void fn_00581eb2();
	void fn_00582480();

	// HYPOTHESIS: the members are those of tTaskPrepareMatchedMission, the class of the object the
	// callers of 0x00581aaf pass.
	int32 field_00;
	int32 field_04;
	int32 field_08;
	int32 field_0c;
	int32 field_10;
};

#endif
