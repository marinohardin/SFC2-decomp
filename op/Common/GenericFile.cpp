// Unit:      Common/GenericFile.cpp
// Functions: 0x006ffcc0 to 0x00702880, 37 in op/UNITS.tsv
// Evidence:  sdk-member (an SDK library object compiled from this file has these functions)
// Profile:   sdk-release (harness/units.json)
#define XSTRING_OUT_OF_LINE_FIND_FIRST_OF	// MATCH-ONLY: find_first_of of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_FIND_FIRST_NOT_OF	// MATCH-ONLY: find_first_not_of of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COMPARE	// MATCH-ONLY: compare of basic_string is called, never emitted here
#define XSTRING_OUT_OF_LINE_COPY_BUFFER	// MATCH-ONLY: _Copy of basic_string is called, never emitted here
#include "unsorted/fn_00404b5e_ctype.h"	// MATCH-ONLY: use_facet of ctype<char> is called, never emitted here
#include "unsorted/fn_0041a2f0_ostream.h"	// MATCH-ONLY: put (0x0041a403) is called, never emitted here
// MATCH-ONLY: VC6 writes out the epilogue at each return in the first function of the file and shares
// one in the later ones, as the original's 0x006ffcc0 does. The stream initializer that this header
// defines is compiled before it.
#include <iostream>
#include "Common/GenericFile.h"
#include "unsorted/fn_00403d05_String.h"
// Declared as defined elsewhere, so this unit only calls them (0x00403af0, 0x0042d2fd, 0x00702cb0,
// 0x0057aa2e, 0x00450d17, 0x00461358; the stream's 0x005b613a, 0x00702a10, 0x00702b90).
// MATCH-ONLY: append is not left out with XSTRING_OUT_OF_LINE_APPEND: VC6 then expands _Eos in 0x006ffcc0.
namespace std
{
template<> string& string::append( size_t _M, char _C );
template<> string::size_type string::find_first_not_of( const char* _S, size_type _P, size_type _N ) const;
template<> string::size_type string::find_last_not_of( const char* _S, size_type _P, size_type _N ) const;
template<> string __cdecl operator+(const char* _L, const string& _R);
template<> string __cdecl operator+(const string& _L, const char* _R);
template<> string __cdecl operator+(const string& _L, const string& _R);
template<> istream::int_type istream::peek(); template<> streambuf::int_type streambuf::sgetc();	// 0x00402cc1
template<> istream& istream::get( char* _S, streamsize _N, char _D );
template<> istream& istream::ignore( streamsize _N, istream::int_type _D );
}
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

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget. In AddItem
// (0x00701360) the string's _Tidy then stays a call for the value's constructor and for
// GetEntryValue's unused answer and is expanded in the value's destructor; in GetSerialText
// (0x00700460) it stays a call for two of the last sum's three temporaries. Both are as in the
// original; what used that budget is not recovered.
inline int fn_00701360_budget( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4];
}

// FUNCTION: STARFLEETOP 0x00700460
std::string tGFEntry::GetSerialText( std::string* prefix )
{
	std::string text;

	// The values are those of eGFEntryType (Common/GenericFile.h).
	switch( (int)field_001c )
	{
	default:
		text = field_0020;
		break;

	case 2:
		text = "\"" + field_0020 + "\"";
		break;

	case 1:
		{
			text = field_0020;
			char point = '.';
			if( ( (const fn_00403d05_String*)&text )->fn_00403d05( &point, 0, 1 ) == -1 )
			{
				text += '.';
			}
		}
		break;

	case 0:
		text = field_0020;
		break;
	}

	text = field_0004 + "=" + text + "\r\n";
	fn_00701360_budget( (const int*)this );
	fn_00701360_budget( (const int*)this );
	fn_00701360_budget( (const int*)this );
	return text;
}

// FUNCTION: STARFLEETOP 0x00700670
void tGFEntry::WriteStream( std::ostream* stream, std::string prefix )
{
	// MATCH-ONLY: the text ends in a scope of its own, before the prefix does: without it VC6 keeps the
	// stores that clear the destroyed text.
	{
		std::string text;
		text = GetSerialText( &prefix );
		int length = text.length();

		if( stream != 0 && length > 0 )
		{
			for( int i = 0; i < length; i++ )
			{
				stream->put( text[i] );
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x007007d0
tGFSection::tGFSection()
{
	field_0004 = "";
	field_001c = 0;
}

// FUNCTION: STARFLEETOP 0x007008f0
tGFSection::tGFSection( std::string name )
{
	field_0004 = name;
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

// FUNCTION: STARFLEETOP 0x00700ae0
tGFSection* tGFSection::CreateSubSection( std::string name )
{
	tGFSection* section = 0;

	if( name.length() != 0 )
	{
		section = new tGFSection( name );
		section->field_0014 = this;

		tGFItem* item = field_001c;
		if( item == 0 )
		{
			field_001c = section;
		}
		else
		{
			// A new section goes to the end of the list.
			for( ; item != 0; item = item->GetNext() )
			{
				if( item->GetNext() == 0 )
				{
					item->field_0018 = section;
					break;
				}
			}
		}
	}

	// MATCH-ONLY: leave no code. With them the string's assign stays a call for the constructor's
	// argument, as in the original; without them VC6 expands it (see fn_00701360_budget).
	fn_00701360_budget( (const int*)this );
	fn_00701360_budget( (const int*)this );
	return section;
}

// FUNCTION: STARFLEETOP 0x00700bd0
tGFEntry* tGFSection::CreateEntry( std::string name, std::string value, tGFEntry::eGFEntryType type )
{
	tGFEntry* entry = 0;

	if( name.length() != 0 )
	{
		entry = new tGFEntry( name, value, type );
		entry->field_0014 = this;

		tGFItem* item = field_001c;
		if( item == 0 )
		{
			field_001c = entry;
		}
		else
		{
			// A new entry goes before the first section (GetType answers 1) that follows an item.
			for( ; item != 0; item = item->GetNext() )
			{
				if( item->GetNext() == 0 || item->GetNext()->GetType() == 1 )
				{
					entry->field_0018 = item->GetNext();
					item->field_0018 = entry;
					break;
				}
			}
		}
	}

	return entry;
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

// FUNCTION: STARFLEETOP 0x00700e60
tGFItem* tGFSection::FindItem( std::string name, eGFItemType type )
{
	std::string rest;
	std::string first;

	if( name.length() == 0 )
	{
		if( GetType() == type )
		{
			return this;
		}
	}
	else
	{
		rest = name;
		first = utilSplitSectionName( &rest );

		bool hasRest = rest.length() > 0;
		if( !hasRest )
		{
			if( GetType() == type && GetName() == first )
			{
				return this;
			}

			for( tGFItem* item = field_001c; item != 0; item = item->GetNext() )
			{
				if( item->GetType() == type && item->GetName() == first )
				{
					return item;
				}
			}
		}
		else
		{
			// The first part names a section (GetType answers 1); the rest is looked up in it.
			for( tGFItem* item = field_001c; item != 0; item = item->GetNext() )
			{
				if( item->GetType() == 1 && item->GetName() == first )
				{
					return item->FindItem( rest, type );
				}
			}
		}
	}

	// MATCH-ONLY: leave no code. With them the string's compare stays a call for this section's own name
	// and _Tidy stays one for rest where the found section answers, as in the original; without them
	// VC6 expands both (see fn_00701360_budget).
	fn_00701360_budget( (const int*)this );
	fn_00701360_budget( (const int*)this );
	return 0;
}

// FUNCTION: STARFLEETOP 0x00701190
bool tGFSection::DeleteItem( std::string name, eGFItemType type )
{
	tGFItem* item = FindItem( name, type );

	if( item != 0 )
	{
		tGFSection* section = item->field_0014;

		if( section != 0 )
		{
			if( section == this )
			{
				tGFItem* previous = section->GetFirst();

				if( previous == item )
				{
					field_001c = item->GetNext();
					delete item;
					return true;
				}

				for( ; previous != 0; previous = previous->GetNext() )
				{
					if( previous->GetNext() == item )
					{
						previous->field_0018 = item->GetNext();
						delete item;
						return true;
					}
				}
			}
			else
			{
				return section->DeleteItem( item->GetName(), item->GetType() );
			}
		}
	}

	return false;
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

// FUNCTION: STARFLEETOP 0x00701520
tGFEntry* tGFSection::AddEntry( std::string name, std::string value, tGFEntry::eGFEntryType type )
{
	std::string first;

	if( name.length() == 0 )
	{
		return 0;
	}

	tGFEntry* entry = (tGFEntry*)FindItem( name, (eGFItemType)0 );
	if( entry != 0 )
	{
		entry->Set( value, type );
		return entry;
	}

	tGFSection* section = this;
	first = utilSplitSectionName( &name );
	while( name.length() != 0 )
	{
		section = section->AddSection( first );
		first = utilSplitSectionName( &name );
	}

	entry = section->CreateEntry( first, value, type );
	return entry;
}

// FUNCTION: STARFLEETOP 0x007017b0
tGFEntry* tGFSection::AddEntry( std::string line )
{
	std::string name;
	std::string value;
	std::string blanks = " \t\n\f\r\v";
	std::string comment = "//";
	tGFEntry::eGFEntryType type;
	char mark;

	int end = ( (const fn_00403d05_String*)&line )->fn_00403d05( comment.c_str(), 0, comment.size() );
	if( end != std::string::npos )
	{
		line.resize( end );
	}

	if( line.length() != 0 )
	{
		mark = '=';
		int position = ( (const fn_00403d05_String*)&line )->fn_00403d05( &mark, 0, 1 );
		if( position < 1 )
		{
			return 0;
		}

		name = line.substr( 0, position );
		int last = name.find_last_not_of( blanks );
		if( last + 1 != name.length() )
		{
			name = name.substr( 0, last + 1 );
		}

		value = line.substr( position + 1 );
		int first = value.find_first_not_of( blanks );
		if( first != 0 )
		{
			value = value.substr( first );
		}
		last = value.find_last_not_of( blanks );
		if( last != std::string::npos )
		{
			value = value.substr( 0, last + 1 );
		}

		// The values are those of eGFEntryType (Common/GenericFile.h).
		if( value[0] != '"' && value[0] != '\'' )
		{
			mark = '.';
			type = (tGFEntry::eGFEntryType)( ( (const fn_00403d05_String*)&value )->fn_00403d05( &mark, 0, 1 ) != -1 );
		}
		else
		{
			type = (tGFEntry::eGFEntryType)2;
			value.erase( 0, 1 );
			if( value[value.length() - 1] == '"' || value[value.length() - 1] == '\'' )
			{
				value.erase( value.length() - 1, 1 );
			}
		}

		return AddEntry( name, value, type );
	}

	return 0;
}

// HYPOTHESIS: differs only where a found section answers: there VC6 calls _Tidy to destroy the name,
// where the original expands it and shares that code with the last return.
// FUNCTION: STARFLEETOP 0x00701db0
tGFSection* tGFSection::AddSection( std::string name )
{
	std::string first;

	if( name.length() == 0 )
	{
		return this;
	}

	first = utilSplitSectionName( &name );

	// The first part names a section (GetType answers 1); the rest is added below it.
	for( tGFItem* item = field_001c; item != 0; item = item->GetNext() )
	{
		if( item->GetType() == 1 && item->GetName() == first )
		{
			return ( (tGFSection*)item )->AddSection( name );
		}
	}

	// MATCH-ONLY: the two budget calls leave no code. With them the string's _Tidy stays a call for
	// CreateSubSection's argument and is expanded for AddSection's, as in the original; without them
	// VC6 does the opposite (see fn_00701360_budget).
	tGFSection* section = CreateSubSection( first );
	fn_00701360_budget( (const int*)this );
	fn_00701360_budget( (const int*)this );
	return section->AddSection( name );
}

// FUNCTION: STARFLEETOP 0x00701fe0
bool tGFSection::GetEntry( std::string name, std::string* value, tGFEntry::eGFEntryType* type )
{
	std::string text;

	tGFEntry* entry = (tGFEntry*)FindItem( name, (eGFItemType)0 );
	if( entry != 0 )
	{
		if( value != 0 )
		{
			*value = entry->GetEntryValue( type );
		}
		return true;
	}

	return false;
}

// FUNCTION: STARFLEETOP 0x00702160
std::string tGFEntry::GetEntryValue( eGFEntryType* type )
{
	if( type != 0 )
	{
		*type = field_001c;
	}

	return field_0020;
}

// FUNCTION: STARFLEETOP 0x007022a0
int tGFSection::GetSerialTextLength( std::string prefix )
{
	int length = GetSerialText( &prefix ).length();

	for( tGFItem* item = field_001c; item != 0; item = item->GetNext() )
	{
		length += item->GetSerialTextLength( prefix );
	}

	return length;
}

// MATCH-ONLY: leaves no code. Its calls below take shares of VC6's inline budget, so that _Tidy stays a
// call for the headings' temporaries and the answer's copy and is expanded in the text's destructor, as
// in the original; what used that budget is not recovered.
inline int fn_emit_00702380( const int* p )
{
	return p[0] + p[1] * p[2] + p[3] * p[4] + p[5] * p[6] + p[7] * p[0] + p[1] * p[3] + p[2] * p[4]
		+ p[3] * p[5] + p[4] * p[6] + p[5] * p[7] + p[6] * p[0] + p[7] * p[1] + p[0] * p[2];
}

// FUNCTION: STARFLEETOP 0x00702380
std::string tGFSection::GetSerialText( std::string* prefix )
{
	std::string text;

	fn_emit_00702380( (const int*)this );
	fn_emit_00702380( (const int*)this );
	fn_emit_00702380( (const int*)this );
	fn_emit_00702380( (const int*)this );
	if( prefix != 0 )
	{
		// The root section has no parent and no heading. A heading is left out when the section's
		// first item is not an entry (GetType answers 0 for one).
		if( prefix->length() == 0 )
		{
			if( field_0014 != 0 )
			{
				*prefix = field_0004;
				if( field_001c == 0 || field_001c->GetType() == 0 )
				{
					text = "[" + *prefix + "]" + "\r\n";
				}
			}
		}
		else
		{
			*prefix = *prefix + "/" + field_0004;
			if( field_001c == 0 || field_001c->GetType() == 0 )
			{
				text = "[" + *prefix + "]" + "\r\n";
			}
		}
	}

	return text;
}

// FUNCTION: STARFLEETOP 0x007025d0
void tGFSection::ReadStream( std::istream* stream )
{
	std::string line;
	char buffer[0x2000];

	if( stream == 0 )
	{
		return;
	}

	tGFSection* section = this;
	int next = stream->peek();
	while( next != -1 && next != 0 )
	{
		stream->get( buffer, sizeof( buffer ), "\r\n"[0] );

		if( buffer[0] != 0 )
		{
			if( buffer[0] == '[' )
			{
				// A heading holds the section's whole path, so it is added from this section.
				line = &buffer[1];
				if( line[line.length() - 1] == ']' )
				{
					line.erase( line.length() - 1, 1 );
				}
				section = AddSection( line );
			}
			else
			{
				line = buffer;
				section->AddEntry( line );
			}
		}

		next = stream->peek();
		while( next == '\n' || next == '\r' )
		{
			stream->ignore();
			next = stream->peek();
		}
	}
}

// FUNCTION: STARFLEETOP 0x00702880
void tGFSection::WriteStream( std::ostream* stream, std::string prefix )
{
	// MATCH-ONLY: a scope of its own for the text, as in tGFEntry::WriteStream (0x00700670).
	{
		std::string text;
		text = GetSerialText( &prefix );
		int length = text.length();

		if( stream != 0 && length != 0 )
		{
			for( int i = 0; i < length; i++ )
			{
				stream->put( text[i] );
			}
		}

		for( tGFItem* item = field_001c; item != 0; item = item->GetNext() )
		{
			item->WriteStream( stream, prefix );
		}
	}
}
