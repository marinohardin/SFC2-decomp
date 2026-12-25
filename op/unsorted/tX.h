//	tX.h: the 0x38-byte node of the target search, built by 0x00520ecf.
// Evidence:  accesses (original name and file unknown)

#ifndef tX_h
#define tX_h 1

#include "unsorted/fn_005717f7_vector.h"

// HYPOTHESIS: the constructor of a class the exe does not name (RTTI's tAIUnitData is the class in
// tAIUnitData.h); the members are guessed from the stores. 0x00521549 destroys both vectors through
// 0x00571a7a, so they are declared as fn_005717f7_vector.
class tX {
public:
	int f0;
	int f4;
	int f8;
	fn_005717f7_vector fc;
	int f1c[2];
	int f24;
	fn_005717f7_vector f28;
	tX(int a, int b, int c, int d);
	void fn_00520f16(char v);
};

#endif // tX_h
