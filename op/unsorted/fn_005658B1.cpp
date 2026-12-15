// Unit:      unsorted/fn_005658B1.cpp
// Functions: 0x005658b1 to 0x005658b1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: container clear of 0x60-byte elements with a virtual destructor; names are placeholders.
class fn_005658b1_Elem
{
public:
	virtual ~fn_005658b1_Elem();
	char pad[0x5c];
};

class fn_005658b1_Vec
{
public:
	void fn_005658b1();
	int m0;
	fn_005658b1_Elem* m4;
	fn_005658b1_Elem* m8;
	fn_005658b1_Elem* mc;
};

// FUNCTION: STARFLEETOP 0x005658b1
void fn_005658b1_Vec::fn_005658b1()
{
	fn_005658b1_Elem* last = m8;
	for (fn_005658b1_Elem* it = m4; it != last; ++it)
		it->~fn_005658b1_Elem();
	operator delete(m4);
	m4 = 0;
	m8 = 0;
	mc = 0;
}
