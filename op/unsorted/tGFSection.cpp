#include "Common/GenericFile.h"

// FUNCTION: STARFLEETOP 0x005b5211
tGFEntry* tGFSection::GetFirstEntry()
{
	// 0 is what tGFEntry::GetType answers.
	return (tGFEntry*) GetFirst( (eGFItemType) 0 );
}
