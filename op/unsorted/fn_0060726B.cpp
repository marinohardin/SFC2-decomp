// HYPOTHESIS: a flag and a dword that its inline constructor clears; its class is unnamed
class fn_00c3a498_Object
{
public:
	fn_00c3a498_Object() : field_0(false), field_4(0) {}

	bool field_0;
	long field_4;
};

// FUNCTION: STARFLEETOP 0x0060726b
fn_00c3a498_Object g_00c3a498;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00607286 is not defined in a unit yet.
void fn_00607286();

// FUNCTION: STARFLEETOP 0x0060727a
void fn_0060727a()
{
	atexit(fn_00607286);
}
