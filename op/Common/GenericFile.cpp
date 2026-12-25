// Unit:      Common/GenericFile.cpp
// Functions: 0x006ffcc0 to 0x00702880, 37 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)

#include "Common/GenericFile.h"

// FUNCTION: STARFLEETOP 0x006ffe60
tGFItem* tGFItem::GetNext( eGFItemType type )
{
	for( tGFItem* item = field_0018; item != 0; item = item->GetNext() )
	{
		if( item->GetType() == type )
		{
			return item;
		}
	}

	return 0;
}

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

// FUNCTION: STARFLEETOP 0x00700d10
tGFSection& tGFSection::Copy( tGFSection& other )
{
	if( &other != this )
	{
		Empty();

		for( tGFItem* item = other.GetFirst(); item != 0; item = item->GetNext() )
		{
			AddItem( item );
		}

		if( field_0014 == 0 || field_0014->FindEntry( other.GetName() ) == 0 )
		{
			Rename( other.GetName() );
		}
	}

	return *this;
}
