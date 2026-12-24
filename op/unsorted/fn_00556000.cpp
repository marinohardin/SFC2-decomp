// Unit:      unsorted/fn_00556000.cpp
// Functions: 0x00556552 to 0x0055664e, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSpecEntry.h"
#include "Common/Database/DatabaseID.h"

// HYPOTHESIS: the owner of this by-value getter is not known (the symbol table takes the name of
// the tID it builds); the body copies a tID held at 0x28. The names are placeholders.
class fn_00556552_owner
{
public:
	nDatabase::tID fn_00556552() const;

	char m_00[0x28];
	nDatabase::tID m_28;
};

// FUNCTION: STARFLEETOP 0x00556552
nDatabase::tID fn_00556552_owner::fn_00556552() const
{
	return m_28;
}

// FUNCTION: STARFLEETOP 0x0055657f
int tSpecEntry::fn_0055657f()
{
	return field_0x38;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00556583_owner
{
public:
	int fn_00556583();

	char	pad00[0x3c];
	int	m_3c;
};

// FUNCTION: STARFLEETOP 0x00556583
int fn_00556583_owner::fn_00556583()
{
	return m_3c;
}
