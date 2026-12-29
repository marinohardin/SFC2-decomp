// Unit:      unsorted/fn_00591000.cpp
// Functions: 0x0059156b to 0x0059165b, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tListBox_Base.h"
#include "unsorted/tSpecEntry.h"

#include "unsorted/fn_005915e2_owner.h"

extern char* g_00869c64[20];

// FUNCTION: STARFLEETOP 0x0059156b
std::string tSpecEntry::fn_0059156b()
{
	if( fn_00559cb4() != -1 )
	{
		return g_00869c64[fn_00559cb4()];
	}
	return "NO CLASS TYPE";
}









// FUNCTION: STARFLEETOP 0x005915e2
int fn_005915e2_owner::fn_005915e2()
{
	return m_4c;
}

#include "unsorted/fn_005915e6_owner.h"









// FUNCTION: STARFLEETOP 0x005915e6
float fn_005915e6_owner::fn_005915e6()
{
	return m_54;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005915ea_owner
{
public:
	int body_005915ea();

	char	pad00[0x68];
	int	m_68;
};

inline int fn_005915ea_owner::body_005915ea()
{
	return m_68;
}

#include "unsorted/tObject_005915ea.h"

// FUNCTION: STARFLEETOP 0x005915ea
tAIData *tObject_005915ea::fn_005915ea()
{
	return (tAIData *)((fn_005915ea_owner *)this)->body_005915ea();
}

// FUNCTION: STARFLEETOP 0x005915ee
unsigned int tListBox_Base::vfunction45()
{
	return field_6C;
}

// FUNCTION: STARFLEETOP 0x005915f2
unsigned int tListBox_Base::vfunction46()
{
	return field_70;
}

#include "unsorted/fn_005915f6_owner.h"









// FUNCTION: STARFLEETOP 0x005915f6
int fn_005915f6_owner::fn_005915f6()
{
	return m_74;
}

#include "unsorted/fn_005915fa_owner.h"









// FUNCTION: STARFLEETOP 0x005915fa
int fn_005915fa_owner::fn_005915fa()
{
	return m_78;
}

// FUNCTION: STARFLEETOP 0x005915fe
tDamageState* tSpecEntry::fn_005915fe()
{
	return &field_0x88;
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x00591643
void fn_00591643()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0059164f
void fn_0059164f()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x0059165b
void fn_0059165b()
{
	atexit(fn_004bd431);
}
