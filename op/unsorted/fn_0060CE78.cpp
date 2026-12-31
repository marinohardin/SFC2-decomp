// Unit:      unsorted/fn_0060CE78.cpp
// Functions: 0x0060ce78 to 0x0060cfe2, 8 in op/UNITS.tsv
#include "Tiger/tstring.h"
#include "unsorted/tTexMgrBmp.h"
#include "unsorted/fn_0052486f_Owner.h"
#include "unsorted/tTexBmpZip.h"
// HYPOTHESIS: the 0x1d4-byte object built by the constructor at 0x0060cfe2; neither RTTI nor the
// symbol table names its class, and only its size is known from the allocation.
class fn_0060cfe2_Object
{
public:
	fn_0060cfe2_Object();
	// HYPOTHESIS: the constructor at 0x0060cf36, which the symbol table lists as tTexBmp's
	// destructor; it takes one argument and its result is used as the object pointer.
	fn_0060cfe2_Object(int param_1);
	~fn_0060cfe2_Object();
	void fn_0060d0d4(int param_1);
	void fn_0060d1bb(int param_1);
	char	field_00;	int	field_04;	void	*field_08;	tString	field_0c;	std::string	field_34;	tString	field_44;
	char	pad06c[0x1d4 - 0x6c];
};

#include "unsorted/fn_0060ceba_Object.h"
// The class is in unsorted/fn_0060ceba_Object.h; empty lines keep the line numbers.












#include "Tiger/tvectormath.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of the matrix below; its destructor is the empty one at
// 0x004bd431.
// FUNCTION: STARFLEETOP 0x0060ce55
void fn_0060ce55()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the object is a tMatrix, from the call to mIdentity and the flag stored at +0x41.
// FUNCTION: STARFLEETOP 0x0060ce66
tMatrix g_00c3a8a8;

// HYPOTHESIS: the one-argument constructor; the parameter's type is unknown, it is only passed on.
// FUNCTION: STARFLEETOP 0x0060ce78
fn_0060ceba_Object::fn_0060ceba_Object(int param_1)
{
	field_00 = new fn_0060cfe2_Object(param_1);
}

// FUNCTION: STARFLEETOP 0x0060ceba
fn_0060ceba_Object::fn_0060ceba_Object()
{
	field_00 = new fn_0060cfe2_Object;
}

// MATCH-ONLY: the cast names the object by the class 0x00524883 is claimed on.
// FUNCTION: STARFLEETOP 0x0060cef7
void fn_0060ceba_Object::fn_0060cef7()
{
	if ( field_00 )
		((fn_0052486f_Owner*)field_00)->fn_00524883();
}

// FUNCTION: STARFLEETOP 0x0060cf03
fn_0060ceba_Object::~fn_0060ceba_Object()
{
	delete field_00;
}

// HYPOTHESIS: the parameter and return types; the argument is only passed on.
// FUNCTION: STARFLEETOP 0x0060cf1a
void fn_0060ceba_Object::fn_0060cf1a(int param_1)
{
	field_00->fn_0060d0d4(param_1);
}

// HYPOTHESIS: a member forwarding to the held object, like 0x0060cf1a; the parameter and return
// types are unknown, the argument is only passed on.
// FUNCTION: STARFLEETOP 0x0060cf28
void fn_0060ceba_Object::fn_0060cf28(int param_1)
{
	field_00->fn_0060d1bb(param_1);
}

// HYPOTHESIS: the argument is the address of a tString; 0x0060ce78 only passes it on.
// FUNCTION: STARFLEETOP 0x0060cf36
fn_0060cfe2_Object::fn_0060cfe2_Object(int param_1)
{
	field_0c = *(const tString*)param_1;
	field_34 = "";
	field_44 = "";
	field_08 = new tTexBmp;
	field_00 = 0;
}

// HYPOTHESIS: the default constructor; the three strings are set to the empty literal at 0x008930a4 and the
// remaining members to zero. Member names and the type of field_08 are unknown.
// FUNCTION: STARFLEETOP 0x0060cfe2
fn_0060cfe2_Object::fn_0060cfe2_Object()
{
	field_0c = "";
	field_34 = "";
	field_44 = "";
	field_08 = 0;
	field_00 = 0;
	field_04 = 0;
}
