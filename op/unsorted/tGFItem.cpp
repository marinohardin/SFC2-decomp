#include "Common/GenericFile.h"

// FUNCTION: STARFLEETOP 0x005b5201
tGFSection* tGFItem::GetNextSection()
{
	// 1 is what tGFSection::GetType answers.
	return (tGFSection*) GetNext( (eGFItemType) 1 );
}
