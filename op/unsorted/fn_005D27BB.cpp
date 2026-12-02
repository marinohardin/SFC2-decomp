#include "Switch/Switch.h"

// HYPOTHESIS: the class of the object fn_005d2a41 and fn_005d2a58 work on; nothing in the exe
// names it. Only the members these bytes need are declared.
class fn_005d2a41_Object
{
public:
	void fn_005d2a41();
	void fn_005d2a58();
	void fn_005d2b03();

	bool m_00;
	nSwitch::tSwitch* m_04;
};

// FUNCTION: STARFLEETOP 0x005d2a41
void fn_005d2a41_Object::fn_005d2a41()
{
	m_04 = nSwitch::tSwitch::fn_00713b20();
	fn_005d2a58();
	m_00 = true;
}

// FUNCTION: STARFLEETOP 0x005d2b03
void fn_005d2a41_Object::fn_005d2b03()
{
	m_00 = false;
	fn_005d2a58();
}
