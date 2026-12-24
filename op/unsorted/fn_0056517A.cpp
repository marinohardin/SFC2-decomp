// Unit:      unsorted/fn_0056517A.cpp
// Functions: 0x0056517a to 0x00565382, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: container clear of 0x54-byte elements with a virtual destructor; names are placeholders.
class fn_00565382_Elem
{
public:
	virtual ~fn_00565382_Elem();
	char pad[0x50];
};

class fn_00565382_Vec
{
public:
	void fn_00565382();
	int m0;
	fn_00565382_Elem* m4;
	fn_00565382_Elem* m8;
	fn_00565382_Elem* mc;
};

// FUNCTION: STARFLEETOP 0x00565382
void fn_00565382_Vec::fn_00565382()
{
	fn_00565382_Elem* last = m8;
	for (fn_00565382_Elem* it = m4; it != last; ++it)
		it->~fn_00565382_Elem();
	operator delete(m4);
	m4 = 0;
	m8 = 0;
	mc = 0;
}
