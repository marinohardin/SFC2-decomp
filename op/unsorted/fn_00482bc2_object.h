//	fn_00482bc2_object.h: the connector whose two sets of values 0x00482bc2 files by name.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00482bc2_object_h
#define fn_00482bc2_object_h 1

#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"

// HYPOTHESIS: a connector with two sets of three values; its original class is not known.
class fn_00482bc2_object : public tConnector
{
public:
	void fn_00482bc2();

	tValueI<tString> field_28[3];
	tValueI<tString> field_e8[3];
};

#endif	// fn_00482bc2_object_h
