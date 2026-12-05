// HYPOTHESIS: a global at 0x00898c40, a byte and a dword cleared by its constructor.
class fn_0040c832_Object
{
public:
	fn_0040c832_Object();
	bool field_0;
	long field_4;
};

inline fn_0040c832_Object::fn_0040c832_Object()
{
	field_0 = 0;
	field_4 = 0;
}

// FUNCTION: STARFLEETOP 0x0040c832
fn_0040c832_Object g_00898c40;
