// Unit:      unsorted/fn_00591000.cpp
// Functions: 0x0059156b to 0x0059165b, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tListBox_Base.h"
#include "unsorted/tSpecEntry.h"

#include "unsorted/fn_005915e2_owner.h"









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
