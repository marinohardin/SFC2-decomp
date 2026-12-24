// Unit:      Common/GenericFile.cpp
// Functions: 0x006ffcc0 to 0x00702880, 37 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "Common/GenericFile.h"

// HYPOTHESIS: only the members are destroyed. inline, as the derived destructors expand it.
// FUNCTION: STARFLEETOP 0x006fffd0
// FUNCTION: STARFLEETOP 0x00700040
inline tGFItem::~tGFItem()
{
}

// HYPOTHESIS: only the members and the base are destroyed.
// FUNCTION: STARFLEETOP 0x00700060
// FUNCTION: STARFLEETOP 0x00700080
tGFEntry::~tGFEntry()
{
}

// FUNCTION: STARFLEETOP 0x007008d0
// FUNCTION: STARFLEETOP 0x00700a40
tGFSection::~tGFSection()
{
	while (field_001c != 0)
	{
		tGFItem* next = field_001c->GetNext();
		delete field_001c;
		field_001c = next;
	}
}
