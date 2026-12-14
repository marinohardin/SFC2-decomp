//	tCalculationData.h: tCalculationData, the base of the AI's calculation inputs and results.
// Evidence:  class name from the exe's RTTI; original file unknown

#ifndef tCalculationData_h
#define tCalculationData_h 1

// HYPOTHESIS: tCalculationData has one four-byte member after its vtable pointer, set from its
// constructor's argument; their names and type are unknown. tCalculationInitData's constructor
// (0x0051d8da) and destructor (0x0051d90e) call its constructor and destructor.
class tCalculationData
{
public:
	tCalculationData(long param_1);
	virtual ~tCalculationData();

	long field_04;
};

typedef char tCalculationData_size_check[ sizeof( tCalculationData ) == 0x8 ? 1 : -1 ];

#endif // tCalculationData_h
