// Unit:      unsorted/fn_005419E4.cpp
// Functions: 0x005419e4 to 0x00541a72, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0xc. The names are placeholders.
class fn_005419ed_owner
{
public:
	nDatabase::tID fn_005419ed() const;

	char m_00[0xc];
	nDatabase::tID m_0c;
};

// FUNCTION: STARFLEETOP 0x005419ed
nDatabase::tID fn_005419ed_owner::fn_005419ed() const
{
	return m_0c;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00541a57 is not defined in a unit yet.
void fn_00541a57();

// FUNCTION: STARFLEETOP 0x00541a4b
void fn_00541a4b()
{
	atexit(fn_00541a57);
}
