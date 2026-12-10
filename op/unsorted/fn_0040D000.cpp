// Unit:      unsorted/fn_0040D000.cpp
// Functions: 0x0040d0b2 to 0x0040d4a1, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/sfcstreams.h"
#include "unsorted/tValueBase.h"

// HYPOTHESIS: parameter names and the int types, from the caller's declaration in
// tSensorGroupSystem.cpp and the pushes here.
void fn_0040d153(tMinMaxFloat* value, int param_1, int param_3);
void fn_0040d208(const char* name, tMinMaxFloat* value, int param_1);
void fn_0040d24d(const char* name, tMinMaxFloat* value, int param_1);

// HYPOTHESIS: parameter types, carried over from fn_0040d153, which passes both on.
void fn_0040d172(tMinMaxFloat* value, int param_1);
void fn_0040d1b5(tMinMaxFloat* value, int param_1);
// HYPOTHESIS: parameter types of the next three, carried over from fn_0040d372's pushes
// and its symbol.
void fn_0040d327(tMinMaxFloat* value, int param_1, int param_3);
void fn_0040d44d(const char* name, tMinMaxFloat* value, int param_1);
void fn_0040d4a1(const char* name, tMinMaxFloat* value, int param_1);
void fn_0040dac7(int* src, tSFCStream& buf);

// HYPOTHESIS: parameter names and that the stream and the value are passed as references.
// FUNCTION: STARFLEETOP 0x0040d0b2
tSFCStream& fn_0040d0b2(tSFCStream& stream, tMinMaxFloat& value)
{
	int num;

	stream.fn_0040d897(&num, 4, 1);
	value.vfunction5((float)num);
	stream.fn_0040d897(&num, 4, 1);
	value.vfunction4((float)num);
	stream.fn_0040d897(&num, 4, 1);
	value.vfunction3((float)num);
	return stream;
}

// FUNCTION: STARFLEETOP 0x0040d11a
void fn_0040d11a(tMinMaxFloat* value, int param_1, int param_3, const char* name)
{
	if (param_3 & 4)
	{
		if (param_3 & 2)
			fn_0040d208(name, value, param_1);
		else
			fn_0040d24d(name, value, param_1);
	}
	else
		fn_0040d153(value, param_1, param_3);
}

// FUNCTION: STARFLEETOP 0x0040d153
void fn_0040d153(tMinMaxFloat* value, int param_1, int param_3)
{
	if (param_3 & 2)
		fn_0040d172(value, param_1);
	else
		fn_0040d1b5(value, param_1);
}

// FUNCTION: STARFLEETOP 0x0040d372
void fn_0040d372(tMinMaxFloat* value, int param_1, int param_3, const char* name)
{
	if (param_3 & 4)
	{
		if (param_3 & 2)
			fn_0040d44d(name, value, param_1);
		else
			fn_0040d4a1(name, value, param_1);
	}
	else
		fn_0040d327(value, param_1, param_3);
}

// HYPOTHESIS: parameter names and that the value and the stream are passed as references.
// FUNCTION: STARFLEETOP 0x0040d3ab
void fn_0040d3ab(tMinMaxFloat& value, tSFCStream& stream)
{
	float num;

	num = value.get_m20();
	fn_0040dac7((int*)&num, stream);
	num = value.get_m1c();
	fn_0040dac7((int*)&num, stream);
	num = value;
	fn_0040dac7((int*)&num, stream);
}
