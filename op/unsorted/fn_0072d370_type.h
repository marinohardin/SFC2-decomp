//	fn_0072d370_type.h: the smart pointer whose assignment is 0x0072d370.
// Evidence:  calls (nSwitch::tObjectDirectory's slot 30, 0x0072a110)

#ifndef fn_0072d370_type_h
#define fn_0072d370_type_h 1

#include "Common/SmartPtr.h"

// HYPOTHESIS: the assignment of a smart pointer whose object has its count 0xc bytes in; neither
// class is known.
struct fn_0072d370_count : public tRefCount
{
};

struct fn_0072d370_object
{
	char field_0[0xc];
	fn_0072d370_count field_c;
};

struct fn_0072d370_type
{
	fn_0072d370_object* field_0;

	fn_0072d370_type& fn_0072d370( const fn_0072d370_type& copy );
};

#endif	// fn_0072d370_type_h
