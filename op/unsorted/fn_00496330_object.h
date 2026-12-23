//	fn_00496330_object.h: the owner of a tEntityConnector and the reconnector bound to it.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00496330_object_h
#define fn_00496330_object_h 1

#include "unsorted/tEntityConnector.h"
#include "unsorted/tReconnector.h"

// HYPOTHESIS: the class of 0x00496330, which allocates a 0x1c4-byte object (the size of
// tEntityConnector) with the constructor 0x004960ba.
class fn_00496330_object
{
public:
	fn_00496330_object();
	~fn_00496330_object();
	void fn_00496462( fn_00496253_record *record );
	void fn_0049647e();

	tEntityConnector *m00;
	// constructed by 0x0047f864 (tReconnector::tReconnector)
	tReconnector m04;
};

#endif	// fn_00496330_object_h
