// Unit:      Common/GenericFile.cpp
// Functions: 0x006ffcc0 to 0x00702880, 37 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
// MATCH-ONLY: VC6 writes out the epilogue at each return in the first function of the file and shares
// one in the later ones, as the original's 0x006ffcc0 does. The stream initializer that this header
// defines is compiled before it.
#include <iostream>
#include "Common/GenericFile.h"

// FUNCTION: STARFLEETOP 0x006ffcc0
std::string utilSplitSectionName( std::string* name )
{
	std::string first;

	if( name != 0 )
	{
		int position = name->find_first_of( "\\/" );

		if( position == -1 )
		{
			first = *name;
			name->resize( 0 );
		}
		else
		{
			first = name->substr( 0, position );
			name->erase( 0, position + 1 );
		}
	}

	return first;
}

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

// HYPOTHESIS: inline, as tGFSection's constructor expands it.
inline tGFItem::tGFItem()
{
	field_0014 = 0;
	field_0018 = 0;
}

// FUNCTION: STARFLEETOP 0x006ffea0
tGFEntry::tGFEntry( std::string name, std::string value, eGFEntryType type )
{
	Set( name, value, type );
}

// HYPOTHESIS: only the members are destroyed. inline, as the derived destructors expand it.
// FUNCTION: STARFLEETOP 0x006fffd0
// FUNCTION: STARFLEETOP 0x00700040
inline tGFItem::~tGFItem()
{
}

// HYPOTHESIS: the base class finds nothing: it uses neither argument and answers the item itself.
// FUNCTION: STARFLEETOP 0x00700010
tGFItem* tGFItem::FindItem( std::string name, eGFItemType type )
{
	return this;
}

// HYPOTHESIS: only the members and the base are destroyed.
// FUNCTION: STARFLEETOP 0x00700060
// FUNCTION: STARFLEETOP 0x00700080
tGFEntry::~tGFEntry()
{
}

// FUNCTION: STARFLEETOP 0x00700100
std::string tGFEntry::Set( std::string name, std::string value, eGFEntryType type )
{
	Rename( name );
	return Set( value, type );
}

// FUNCTION: STARFLEETOP 0x007001e0
std::string tGFEntry::Set( std::string value, eGFEntryType entryType )
{
	field_001c = entryType;
	field_0020 = value;
	return value;
}

// FUNCTION: STARFLEETOP 0x00700330
tGFEntry* tGFSection::FindEntry( std::string name )
{
	return (tGFEntry*)FindItem( name, (eGFItemType)0 );
}

// FUNCTION: STARFLEETOP 0x007003c0
int tGFEntry::GetSerialTextLength( std::string prefix )
{
	return GetSerialText( &prefix ).length();
}

// FUNCTION: STARFLEETOP 0x007007d0
tGFSection::tGFSection()
{
	field_0004 = "";
	field_001c = 0;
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

// FUNCTION: STARFLEETOP 0x00700d90
void tGFSection::Empty()
{
	tGFItem* next;

	for( tGFItem* item = GetFirst(); item != 0; item = next )
	{
		next = item->GetNext();
		DeleteItem( item->GetName(), item->GetType() );
	}
}

// FUNCTION: STARFLEETOP 0x00700de0
tGFItem* tGFSection::GetFirst( eGFItemType type )
{
	for( tGFItem* item = GetFirst(); item != 0; item = item->GetNext() )
	{
		if( item->GetType() == type )
		{
			return item;
		}
	}

	return 0;
}

// FUNCTION: STARFLEETOP 0x00700e20
int tGFSection::GetEntryCount()
{
	int count = 0;

	for( tGFEntry* entry = GetFirstEntry(); entry != 0; entry = entry->GetNextEntry() )
	{
		count++;
	}

	return count;
}

// FUNCTION: STARFLEETOP 0x00700e40
int tGFSection::GetSectionCount()
{
	int count = 0;

	for( tGFSection* section = GetFirstSection(); section != 0; section = section->GetNextSection() )
	{
		count++;
	}

	return count;
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that the
// string's _Tidy stays a call for the value's constructor and for GetEntryValue's unused answer
// and is expanded in the value's destructor, as in the original; what used that budget is not recovered.
inline int fn_00701360_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x00701360
tGFItem* tGFSection::AddItem( tGFItem* item )
{
	std::string value;
	tGFEntry::eGFEntryType type;

	if( item != 0 )
	{
		// The values are GetType's answers (Common/GenericFile.h).
		switch( (int)item->GetType() )
		{
		case 0:
			( (tGFEntry*)item )->GetEntryValue( &value, &type );
			return AddEntry( item->GetName(), value, type );

		case 1:
			{
				tGFSection* section = AddSection( item->GetName() );
				if( section != 0 )
				{
					for( tGFItem* child = ( (tGFSection*)item )->GetFirst(); child != 0; child = child->GetNext() )
					{
						section->AddItem( child );
					}
				}
				return section;
			}
		}
	}

	fn_00701360_budget( (const int*)item );
	fn_00701360_budget( (const int*)item );
	return 0;
}
