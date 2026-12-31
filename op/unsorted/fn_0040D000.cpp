// Unit:      unsorted/fn_0040D000.cpp
// Functions: 0x0040d0b2 to 0x0040d4a1, 14 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdio.h>

#include "unsorted/sfcstreams.h"
#include "unsorted/tMinMaxInt.h"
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
void fn_0040dae4(int* dst, tSFCStream& buf);
tSFCStream& fn_0040d2d7(tSFCStream& stream, tMinMaxFloat& value);
void fn_0040d3ab(tMinMaxFloat& value, tSFCStream& stream);
void fn_0040d3ee(tMinMaxFloat& value, tSFCStream& stream);
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );
void fn_0040d924(int* p, tSFCStream& buf);
void fn_0040d9bf(unsigned int* p, tSFCStream& buf);

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040d0a6
void fn_0040d0a6()
{
	atexit(fn_004bd431);
}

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

// HYPOTHESIS: the second parameter is the stream; the floats are written as the 4-byte values
// they are stored as.
// FUNCTION: STARFLEETOP 0x0040d172
void fn_0040d172(tMinMaxFloat* value, int param_1)
{
	int num;

	num = *(int*)&value->m20;
	fn_0040d924(&num, *(tSFCStream*)param_1);
	num = *(int*)&value->m1c;
	fn_0040d924(&num, *(tSFCStream*)param_1);
	num = *(int*)&value->m18;
	fn_0040d924(&num, *(tSFCStream*)param_1);
}

// HYPOTHESIS: the object is a tMinMaxInt, as in fn_0040d24d.
// FUNCTION: STARFLEETOP 0x0040d1b5
void fn_0040d1b5(tMinMaxFloat* value, int param_1)
{
	unsigned int num;

	fn_0040d9bf(&num, *(tSFCStream*)param_1);
	((tMinMaxInt*)value)->vfunction4(num);
	fn_0040d9bf(&num, *(tSFCStream*)param_1);
	((tMinMaxInt*)value)->vfunction3(num);
	fn_0040d9bf(&num, *(tSFCStream*)param_1);
	((tMinMaxInt*)value)->vfunction2(num);
}

// HYPOTHESIS: the third parameter of the caller is the stream; the floats are passed to the
// format as the 4-byte values they are stored as.
// FUNCTION: STARFLEETOP 0x0040d208
void fn_0040d208(const char* name, tMinMaxFloat* value, int param_1)
{
	char text[256];

	((tSFCStream*)param_1)->fn_0040d815();
	sprintf(text, "%s = min=%ld max=%ld val=%ld", name, *(long*)&value->m20,
		*(long*)&value->m1c, *(long*)&value->m18);
	((tSFCStream*)param_1)->fn_0040e744(text);
}

// HYPOTHESIS: the object is a tMinMaxInt, as the members tSensorGroupSystem passes to
// fn_0040d11a are; the parameter keeps the type the callers' declarations give it.
// FUNCTION: STARFLEETOP 0x0040d24d
void fn_0040d24d(const char* name, tMinMaxFloat* value, int param_1)
{
	char text[256];
	char format[256];
	long max;
	long min;
	long val;

	((tSFCStream*)param_1)->fn_0040d841();
	strcpy(format, name);
	strcat(format, " = min=%ld max=%ld val=%ld");
	((tSFCStream*)param_1)->fn_0040e70f(text);
	sscanf(text, format, &min, &max, &val);
	((tMinMaxInt*)value)->vfunction4(min);
	((tMinMaxInt*)value)->vfunction3(max);
	((tMinMaxInt*)value)->vfunction2(val);
}

// HYPOTHESIS: parameter names and that the stream and the value are passed as references.
// FUNCTION: STARFLEETOP 0x0040d2d7
tSFCStream& fn_0040d2d7(tSFCStream& stream, tMinMaxFloat& value)
{
	float num;

	num = value.get_m20();
	stream.fn_0040d867(&num, 4, 1);
	num = value.get_m1c();
	stream.fn_0040d867(&num, 4, 1);
	num = value;
	stream.fn_0040d867(&num, 4, 1);
	return stream;
}

// FUNCTION: STARFLEETOP 0x0040d327
void fn_0040d327(tMinMaxFloat* value, int param_1, int param_3)
{
	if (param_3 & 2)
	{
		if (param_3 & 8)
			fn_0040d2d7(*(tSFCStream*)param_1, *value);
		else
			fn_0040d3ab(*value, *(tSFCStream*)param_1);
	}
	else
	{
		if (param_3 & 8)
			fn_0040d0b2(*(tSFCStream*)param_1, *value);
		else
			fn_0040d3ee(*value, *(tSFCStream*)param_1);
	}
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

// HYPOTHESIS: parameter names and that the value and the stream are passed as references.
// FUNCTION: STARFLEETOP 0x0040d3ee
void fn_0040d3ee(tMinMaxFloat& value, tSFCStream& stream)
{
	float num;

	fn_0040dae4((int*)&num, stream);
	value.vfunction5(num);
	fn_0040dae4((int*)&num, stream);
	value.vfunction4(num);
	fn_0040dae4((int*)&num, stream);
	value.vfunction3(num);
}

// HYPOTHESIS: the third parameter of the caller is the stream, as in fn_0040d208.
// FUNCTION: STARFLEETOP 0x0040d44d
void fn_0040d44d(const char* name, tMinMaxFloat* value, int param_1)
{
	char text[256];

	((tSFCStream*)param_1)->fn_0040d815();
	sprintf(text, "%s = min=%f max=%f val=%f", name, value->get_m20(), value->get_m1c(), (float)*value);
	((tSFCStream*)param_1)->fn_0040e744(text);
}

// HYPOTHESIS: the third parameter of the caller is the stream, as in fn_0040d24d.
// FUNCTION: STARFLEETOP 0x0040d4a1
void fn_0040d4a1(const char* name, tMinMaxFloat* value, int param_1)
{
	char text[256];
	char format[256];
	float max;
	float min;
	float val;

	((tSFCStream*)param_1)->fn_0040d841();
	strcpy(format, name);
	strcat(format, " = min=%f max=%f val=%f");
	((tSFCStream*)param_1)->fn_0040e70f(text);
	sscanf(text, format, &min, &max, &val);
	value->vfunction5(min);
	value->vfunction4(max);
	value->vfunction3(val);
}

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x0040d54b
void fn_0040d54b()
{
	atexit(fn_004bd431);
}
