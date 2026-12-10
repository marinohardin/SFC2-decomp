// Unit:      unsorted/fn_0060CE78.cpp
// Functions: 0x0060ce78 to 0x0060cfe2, 8 in op/UNITS.tsv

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

	char	pad000[0x1d4];
};

// HYPOTHESIS: an unnamed class whose first member points to a fn_0060cfe2_Object.
// HYPOTHESIS: the same class as C_0060cf03, which unsorted/fn_0060C000.cpp declares for the object
// at +0x00 of tObject_0090b730; its destructor is 0x0060cf03.
class fn_0060ceba_Object
{
public:
	fn_0060ceba_Object();
	fn_0060ceba_Object(int param_1);
	~fn_0060ceba_Object();
	void fn_0060cf1a(int param_1);
	void fn_0060cf28(int param_1);

	fn_0060cfe2_Object	*field_00;
};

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
