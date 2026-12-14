#include "Common/GenericFile.h"

// FUNCTION: STARFLEETOP 0x005b5211
tGFEntry* tGFSection::GetFirstEntry()
{
	// 0 is what tGFEntry::GetType answers.
	return (tGFEntry*) GetFirst( (eGFItemType) 0 );
}

// FUNCTION: STARFLEETOP 0x005b5219
tGFSection* tGFSection::GetFirstSection()
{
	// 1 is what tGFSection::GetType answers.
	return (tGFSection*) GetFirst( (eGFItemType) 1 );
}
