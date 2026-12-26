//	fn_00618990_Element.h: an element of the compound addresses the providers build.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00618990_Element_h
#define fn_00618990_Element_h 1

#include <windows.h>

// HYPOTHESIS: one element of a compound address; its size and fields fit DirectPlay's.
struct fn_00618990_Element
{
	GUID f0;
	unsigned long f10;
	const void* f14;
};

#endif	// fn_00618990_Element_h
