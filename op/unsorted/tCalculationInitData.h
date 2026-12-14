//	tCalculationInitData.h: tCalculationInitData, the base of the AI's unit data.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tCalculationInitData_h
#define tCalculationInitData_h 1

#include "unsorted/tCalculationData.h"

// RTTI gives tCalculationData as the base; the constructor (0x0051d8da) calls tCalculationData's
// constructor with its argument and the destructor (0x0051d90e) calls its destructor. It adds no
// member: the class with vtable 0x007b0208 builds its first own member at +0x8 (0x00520b5e).
class tCalculationInitData : public tCalculationData
{
public:
	tCalculationInitData(int a);
	virtual ~tCalculationInitData();
};

typedef char tCalculationInitData_size_check[ sizeof( tCalculationInitData ) == 0x8 ? 1 : -1 ];

#endif // tCalculationInitData_h
