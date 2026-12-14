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

// FUNCTION: STARFLEETOP 0x005b5221
bool tGFSection::vfunction20( std::string name )
{
	// 0 is what tGFEntry::GetType answers.
	return DeleteItem( name, (eGFItemType) 0 );
}

// FUNCTION: STARFLEETOP 0x005b5270
bool tGFSection::vfunction21( std::string name )
{
	// 1 is what tGFSection::GetType answers.
	return DeleteItem( name, (eGFItemType) 1 );
}
