// Unit:      unsorted/fn_0052BD86.cpp
// Functions: 0x0052bd86 to 0x0052bd86, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>
#include <string.h>
#include "Tiger/tstring.h"

// HYPOTHESIS: the owner and the destination are unknown (a record holding two strings, built
// from an object holding two tStrings); the shape is the only evidence.
struct fn_0052bd86_record
{
	int m_0;
	std::string m_4;
	int m_14;
	std::string m_18;
	int m_28;
};

class fn_0052bd86_owner
{
public:
	void fn_0052bd86(fn_0052bd86_record *record);

	char pad00[0x4];
	int m_4;
	tString m_8;
	int m_30;
	tString m_34;
	int m_5c;
};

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
