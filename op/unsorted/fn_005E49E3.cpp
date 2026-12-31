// Unit:      unsorted/fn_005E49E3.cpp
// Functions: 0x005e49e3 to 0x005e4a72, 7 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaClientMapPanel.h"

void __fastcall fn_005c7fc6(char* param_1, int, float param_2);

#include "unsorted/fn_005e49e3_Object.h"
// The class is in unsorted/fn_005e49e3_Object.h; empty lines keep the line numbers.














#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005e49c0
void fn_005e49c0()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global tMatrix at 0x00c390d0; its name is not known.
// FUNCTION: STARFLEETOP 0x005e49d1
tMatrix g_00c390d0;

// FUNCTION: STARFLEETOP 0x005e49e3
fn_005e49e3_Object::fn_005e49e3_Object()
	: m_00(0), m_04(0), m_08(0), m_0c(0), m_10(0, 0)
{
}

// FUNCTION: STARFLEETOP 0x005e4a01
void fn_005e49e3_Object::fn_005e4a01(int param_1, long param_2, int param_3, int param_4, long param_5)
{
	// MATCH-ONLY: the original calls 0x005c7fc6 as a member with one stack argument; its unit
	// writes it as a __fastcall function with a dummy edx argument, which would load edx here.
	union {
		void (__fastcall* function)(char*, int, float);
		void (fn_005e49e3_Object::*member)(long);
	} setter;
	setter.function = fn_005c7fc6;
	fn_005e4a72(param_1);
	(this->*setter.member)(param_2);
	fn_005e4a5f(param_3);
	fn_005e4a68(param_4);
	// HYPOTHESIS: the last two setters are bodies the linker shares with other classes.
	((tMetaClientMapQueue*)this)->fn_0054b6cf(param_5);
}

// HYPOTHESIS: the object's class is declared only inside other units, so the word at +0x27a is
// read through its address.
class fn_0060a54d_class;
fn_0060a54d_class* fn_00607d61();

// FUNCTION: STARFLEETOP 0x005e4a3c
int fn_005e4a3c()
{
	short* value = (short*)((char*)fn_00607d61() + 0x27a);
	return *value + 0x71;
}

// FUNCTION: STARFLEETOP 0x005e4a4d
int fn_005e4a4d()
{
	// HYPOTHESIS: the second of the words that start at +0x27a.
	short* value = (short*)((char*)fn_00607d61() + 0x27a);
	return value[1] + 0x7e;
}

// FUNCTION: STARFLEETOP 0x005e4a5f
void fn_005e49e3_Object::fn_005e4a5f(int param_1)
{
	m_00 = param_1;
}

// FUNCTION: STARFLEETOP 0x005e4a68
void fn_005e49e3_Object::fn_005e4a68(int param_1)
{
	m_04 = param_1;
}

// FUNCTION: STARFLEETOP 0x005e4a72
void fn_005e49e3_Object::fn_005e4a72(int param_1)
{
	m_08 = param_1;
}
