//	fn_005edda5_object.h: the 0x1b0-byte mission object 0x005edc3b makes and hands out.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005edda5_object_h
#define fn_005edda5_object_h 1

#include <string>
#include <vector>

#include "Common/Thread/Optex.h"
#include "unsorted/fn_005ef78c_elem.h"
#include "unsorted/tMatchedMission.h"

class tClock;
class tRelay;

// HYPOTHESIS: an unnamed class, the object whose other members fn_005ee1f6_owner.h lays out by
// offset. The members here are those its constructor (0x005edca8) and destructor (0x005edda5)
// make and destroy; their names are not recovered.
class fn_005edda5_object
{
public:
	fn_005edda5_object();
	~fn_005edda5_object();

	tRelay*	field_00;
	bool	field_04;
	std::vector< fn_005ef78c_elem >	field_08;
	tMatchedMission	field_18;
	std::string	field_14c;
	std::string	field_15c;
	std::string	field_16c;
	long	field_17c;
	long	field_180;
	long	field_184;
	int32u	field_188;
	int32u	field_18c;
	tClock*	field_190;
	int32u	field_194;
	bool	field_198;
	tOptex	field_19c;
};

typedef char fn_005edda5_object_size_is_0x1b0[ sizeof( fn_005edda5_object ) == 0x1b0 ? 1 : -1 ];

#endif	// fn_005edda5_object_h
