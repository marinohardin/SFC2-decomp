// Unit:      unsorted/fn_0052BD86.cpp
// Functions: 0x0052bd86 to 0x0052bd86, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>
#include <string.h>
#include "Tiger/tstring.h"
#include "unsorted/fn_0052bd86_owner.h"
























// FUNCTION: STARFLEETOP 0x0052bd86
void fn_0052bd86_owner::fn_0052bd86(fn_0052bd86_record *record)
{
	record->m_0 = m_4;
	char *first = m_8.mCharStr(0);
	record->m_4.assign(first, strlen(first));
	record->m_14 = m_30;
	char *second = m_34.mCharStr(0);
	record->m_18.assign(second, strlen(second));
	record->m_28 = m_5c;
}
