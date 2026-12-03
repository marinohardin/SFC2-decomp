// Unit:      unsorted/fn_0060CE78.cpp
// Functions: 0x0060ce78 to 0x0060cfe2, 8 in op/UNITS.tsv

// HYPOTHESIS: the 0x1d4-byte object built by the constructor at 0x0060cfe2; neither RTTI nor the
// symbol table names its class, and only its size is known from the allocation.
class fn_0060cfe2_Object
{
public:
	fn_0060cfe2_Object();

	char	pad000[0x1d4];
};

// HYPOTHESIS: an unnamed class whose first member points to a fn_0060cfe2_Object.
class fn_0060ceba_Object
{
public:
	fn_0060ceba_Object();

	fn_0060cfe2_Object	*field_00;
};

// FUNCTION: STARFLEETOP 0x0060ceba
fn_0060ceba_Object::fn_0060ceba_Object()
{
	field_00 = new fn_0060cfe2_Object;
}
