class fn_0060a54d_class;
fn_0060a54d_class* fn_00607d61();

// HYPOTHESIS: a small object that keeps the pointer 0x00607d61 returns; its class is unnamed
class fn_006071ba_Object
{
public:
	fn_006071ba_Object();

	fn_0060a54d_class* field_0;
};

// FUNCTION: STARFLEETOP 0x006071ba
fn_006071ba_Object::fn_006071ba_Object()
{
	field_0 = fn_00607d61();
}

bool fn_0046a62d(char *name);

// FUNCTION: STARFLEETOP 0x006071c8
void fn_006071c8()
{
	fn_0046a62d("PanelMgr");
}
