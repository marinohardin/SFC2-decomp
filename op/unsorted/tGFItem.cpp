#include "Common/GenericFile.h"

// FUNCTION: STARFLEETOP 0x005b5201
tGFSection* tGFItem::GetNextSection()
{
	// 1 is what tGFSection::GetType answers.
	return (tGFSection*) GetNext( (eGFItemType) 1 );
}

// FUNCTION: STARFLEETOP 0x005b5209
tGFEntry* tGFItem::GetNextEntry()
{
	// 0 is what tGFEntry::GetType answers.
	return (tGFEntry*) GetNext( (eGFItemType) 0 );
}
