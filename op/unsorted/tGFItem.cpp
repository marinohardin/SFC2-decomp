#include "Common/GenericFile.h"

// HYPOTHESIS: slot 8 of tGFItem's vftable. The SDK library's copy of the same body is claimed as
// tGFItem::GetNext (0x0066eb10), so the game's is on a stand-in.
class fn_005b51fd_item
{
public:
	tGFItem* fn_005b51fd();

	char field_00[0x18];
	tGFItem* field_18;
};

// FUNCTION: STARFLEETOP 0x005b51fd
tGFItem* fn_005b51fd_item::fn_005b51fd()
{
	return field_18;
}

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
