// Unit:      unsorted/fn_005B56D5.cpp
// Functions: 0x005b56d5 to 0x005b5ae0, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/fn_00404b5e_ctype.h"	// MATCH-ONLY: use_facet of ctype<char> is called, never emitted here
#include <stdio.h>
#include <string>
#include "Common/GenericFile.h"

// The names of the two data types a file can hold; the second is "binary".
extern const char* g_0086fe9c;
extern const char* g_0086fea0;

#include "unsorted/fn_005b56d5_owner.h"
#include <istream>
#include "unsorted/tDataFactory.h"
#include "unsorted/fn_0040503b.h"
#include "unsorted/fn_00403d05_String.h"










// FUNCTION: STARFLEETOP 0x005b56d5
bool fn_005b56d5_owner::fn_005b56d5( int type )
{
	char text[32];

	if( m_2c ) {
		switch( type ) {
		case 0:
			m_2c->AddEntry( "Data/type", g_0086fe9c, tGFEntry::eGFEntryType( 2 ) );
			m_2c->vfunction20( "Warning" );
			m_2c->vfunction21( "Data/Sizes" );
			m_2c->vfunction21( "Data/Offsets" );
			break;

		case 1:
			m_2c->AddEntry( "Data/type", g_0086fea0, tGFEntry::eGFEntryType( 2 ) );
			m_2c->AddEntry( "Warning", "Do not manually edit this file.", tGFEntry::eGFEntryType( 2 ) );
			m_2c->AddEntry( "Data/Offsets/Data", "0", tGFEntry::eGFEntryType( 0 ) );
			m_2c->AddEntry( "Data/Offsets/Text", "0", tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( char* ) );
			m_2c->AddEntry( "Data/Sizes/string", text, tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( int ) );
			m_2c->AddEntry( "Data/Sizes/int", text, tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( float ) );
			m_2c->AddEntry( "Data/Sizes/float", text, tGFEntry::eGFEntryType( 0 ) );
			sprintf( text, "%d", sizeof( int ) );
			m_2c->AddEntry( "Data/Sizes/index", text, tGFEntry::eGFEntryType( 0 ) );
			break;
		}
		return true;
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x005b5a32
tGFSection* fn_005b56d5_owner::fn_005b5a32( std::string name )
{
	return m_38 ? m_38->FindSection( name ) : 0;
}

// FUNCTION: STARFLEETOP 0x005b5a9e
bool fn_005b56d5_owner::fn_005b5a9e( void* target, tGFSection* section, void* context )
{
	if( section && context ) {
		for( tGFSection* child = section->GetFirstSection(); child; child = child->GetNextSection() )
			fn_005b5ae0( target, child, context );
		return true;
	}
	return false;
}

// Reads the data of one declared item from the stream into the context section: a number, a text or
// the members of a class, once or as often as an array's count says. The original never reads past
// a text's first character (0x005b5e76): its loop ends only when that character is 0 or EOF.
// FUNCTION: STARFLEETOP 0x005b5ae0
bool fn_005b56d5_owner::fn_005b5ae0( void* target, tGFSection* section, void* context )
{
	std::string typeName;
	std::string value;
	std::string name;
	tGFEntry::eGFEntryType entryType;
	char text[0x100];
	bool result;

	if( section && context && section->GetEntry( "type",&typeName, &entryType ) ) {
		name = section->GetName();

		std::istream* stream = (std::istream*)target;
		tGFSection* parent = (tGFSection*)context;
		int count = 1;
		bool isArray = false;
		int typeIndex = ( (tDataFactory*)this )->fn_005b5136( typeName );

		section->GetEntry( "range",&value, &entryType );
		{
			char mark = ':';
			int position = ( (const fn_00403d05_String*)&value )->fn_00403d05( &mark, 0, 1 );
			if( position > -1 )
				value.erase( position );
		}
		if( fn_0040503b( value, "array" ) ) {
			isArray = true;
			*m_14c = 0;
			stream->read( m_4c, m_3c[0] );
			count = *m_14c;
			parent = parent->AddSection( name );
		}

		for( int i = 0; i < count; i++ ) {
			if( isArray ) {
				sprintf( text, "%d", i );
				name = text;
			}

			switch( typeIndex ) {
			case 0:
			case 3:
				entryType = tGFEntry::eGFEntryType_Int;
				*m_14c = 0;
				stream->read( m_4c, m_3c[typeIndex] );
				sprintf( text, "%d", *m_14c );
				value = text;
				parent->AddEntry( name, value, entryType );
				break;

			case 1:
				entryType = tGFEntry::eGFEntryType_Float;
				*m_150 = 0;
				stream->read( m_4c, m_3c[1] );
				sprintf( text, "%f", *m_150 );
				value = text;
				parent->AddEntry( name, value, entryType );
				break;

			case 2:
				{
					entryType = tGFEntry::eGFEntryType_String;
					*m_14c = 0;
					stream->read( m_4c, m_3c[2] );
					m_24 = stream->tellg();
					stream->seekg( m_28 + m_20 + *m_14c );
					char character = stream->peek();
					value = "";
					while( character && character != EOF )
						value += character;
					stream->seekg( m_24 );
					parent->AddEntry( name, value, entryType );
				}
				break;

			default:
				{
					tGFSection* classSection = m_30->FindSection( typeName );
					if( classSection ) {
						std::string kind;
						if( classSection->GetEntry( "type", &kind, 0 ) && fn_0040503b( kind, "class" ) )
							fn_005b5a9e( stream, classSection, parent->AddSection( name ) );
					}
				}
				break;
			}
		}
		result = true;
	}
	else
		result = false;
	return result;
}
