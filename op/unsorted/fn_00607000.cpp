class fn_0060a54d_class;
fn_0060a54d_class* fn_00607d61();

// HYPOTHESIS: a flag and a dword that its inline constructor clears; its class is unnamed
class fn_00c3a440_Object
{
public:
	fn_00c3a440_Object() : field_0(false), field_4(0) {}

	bool field_0;
	long field_4;
};

// FUNCTION: STARFLEETOP 0x0060711a
fn_00c3a440_Object g_00c3a440;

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

// HYPOTHESIS: a one-byte flag; only the width of the read is known
extern bool g_00c3a688;

// FUNCTION: STARFLEETOP 0x006071d4
bool fn_006071d4()
{
	return g_00c3a688;
}
