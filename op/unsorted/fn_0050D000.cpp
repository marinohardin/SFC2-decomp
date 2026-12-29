// Unit:      unsorted/fn_0050D000.cpp
// Functions: 0x0050d0fa to 0x0050deb5, 22 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <list>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Tiger/tbasic.h"
#include "Tiger/tbasicfile.h"
#include "unsorted/fn_0050cc11_entry.h"
#include "unsorted/fn_0050cc11_type.h"
#include "unsorted/fn_0050de56_element.h"
#include "unsorted/tSndMgr_Miles.h"
#include "unsorted/fn_0050cec5_Owner.h"

// The list's insert is written out in unsorted/fn_0046A000.cpp; declared here so that it stays a call.
template<> std::list<int>::iterator std::list<int>::insert( iterator _P, const int& _X );
// Defined below.
template<> std::list<fn_0050de56_element>::iterator std::list<fn_0050de56_element>::insert( iterator _P, const fn_0050de56_element& _X );
void dc_SkipEmptyRows( ParseTabData *param_1, unsigned long *param_2 );
void __cdecl fn_007364c0(char *aDest, const char *aSource);
void __cdecl fn_007364d0(char *aDest, const char *aSource);

// FUNCTION: STARFLEETOP 0x0050d0fa
char fn_0050cc11_type::fn_0050d0fa( unsigned short param_1, const char *param_2, const char *param_3, long param_4, fn_0050cc11_type *param_5, fn_0050cc11_type *param_6, fn_0050cc11_type *param_7 )
{
	fn_0050de56_element element;

	if ( param_4 == 0 )
	{
		assert( param_3 );
		assert( param_2 );
		assert( strlen( param_3 ) < 16 );
		assert( strlen( param_2 ) < 16 );
		strncpy( (char *)&element.field_0[0], param_2, 15 );
		strncpy( (char *)&element.field_0[4], param_3, 15 );
		element.field_0[8] = (int)param_7;
		field_0.push_back( element );
		return 1;
	}
	else if ( param_4 == 1 )
	{
		assert( param_3 );
		assert( param_2 );
		assert( strlen( param_3 ) < 16 );
		assert( strlen( param_2 ) < 16 );
		strncpy( (char *)&element.field_0[0], param_2, 15 );
		strncpy( (char *)&element.field_0[4], param_3, 15 );
		element.field_0[8] = (int)param_7;
		field_c.push_back( element );
		return 1;
	}
	else if ( param_4 == 2 )
	{
		fn_0050cc11_entry *entry = 0;

		assert( param_3 );
		assert( param_2 );
		assert( strlen( param_3 ) < 16 );
		assert( strlen( param_2 ) < 16 );
		for ( std::list<fn_0050cc11_entry*>::iterator it = field_18.begin(); it != field_18.end(); ++it )
		{
			if ( (*it)->field_2 == param_1 )
			{
				entry = *it;
				break;
			}
		}
		if ( !entry )
		{
			entry = new fn_0050cc11_entry( field_38, param_1, 2, param_5, param_6 );
			if ( !entry )
				return 0;
			( (std::list<int>&)field_18 ).push_back( (const int&)entry );
		}
		strncpy( (char *)&element.field_0[0], param_2, 15 );
		strncpy( (char *)&element.field_0[4], param_3, 15 );
		element.field_0[8] = (int)param_7;
		( (std::list<fn_0050de56_element>&)entry->field_8 ).push_back( element );
		return 1;
	}
	else if ( param_4 == 3 )
		assert( 0 );
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050d40c
char fn_0050cb59_object::dc_ReadLinks( ParseTabData *table )
{
	char *name;
	char *text;

	unsigned long row = 0;

	while ( 1 )
	{
		if ( row >= table->vfunction9() )
			return 1;
		dc_SkipEmptyRows( table, &row );
		table->vfunction8( row, 0, &name );
		table->vfunction8( row, 1, &text );
		int id = atoi( text );
		++row;

		fn_0050cc11_type *object = 0;
		for ( std::list<int>::iterator it = field_3b8.begin(); it != field_3b8.end(); ++it )
		{
			if ( ( (fn_0050cc11_type*)*it )->field_38 == id )
			{
				object = (fn_0050cc11_type*)*it;
				break;
			}
		}
		assert( object );

		dc_SkipEmptyRows( table, &row );
		table->vfunction8( row, 0, &text );
		unsigned long count = atoi( text );
		++row;
		for ( unsigned long column = 1; fn_0050cef5( table, object, row, count, column ); ++column )
			;
		row += count + 1;
	}
}

// HYPOTHESIS: advances the row until the table has a text in its first column, or runs out.
// FUNCTION: STARFLEETOP 0x0050d503
void dc_SkipEmptyRows( ParseTabData *table, unsigned long *row )
{
	char *text;

	for ( ; *row < table->vfunction9(); ++*row )
	{
		if ( table->vfunction8( *row, 0, &text ) )
			break;
	}
}

// FUNCTION: STARFLEETOP 0x0050d539
char fn_0050cb59_object::dc_LoadMusic( tSndMgr_Miles *soundManager, const char *zipName, const char *tableName )	// called with SFCMusic.zip and SFCMusic.txt
{
	ParseTabData table;
	char result = 0;

	field_3c4 = soundManager;
	field_60.mInit( zipName );
	field_2b4 = tBasicFile::mNewBasicFile();
	if ( field_2b4 && tBasicFile::mInit( 1 ) )
	{
		result = field_2b4->mOpenForRead( zipName );
		if ( result )
		{
			table.field_0012 = 1;
			result = table.vfunction1( tableName );
			if ( result )
			{
				result = fn_0050ccaa( &table );
				if ( result )
					result = dc_ReadLinks( &table );
			}
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0050d5ec
void fn_0050cb59_object::fn_0050d5ec( unsigned short param_1, char *param_2 )
{
	field_2 = 1;
	*param_2 = 0;
	if ( field_3c4->vfunction6() )
	{
		if ( field_c )
		{
			if ( field_c->field_38 == param_1 )
				return;
		}
		else if ( param_1 == field_0 )
			return;
	}

	fn_0050cc11_type *object = 0;
	for ( std::list<int>::iterator it = field_3b8.begin(); it != field_3b8.end(); ++it )
	{
		if ( ( (fn_0050cc11_type*)*it )->field_38 == param_1 )
		{
			object = (fn_0050cc11_type*)*it;
			break;
		}
	}
	if ( object )
	{
		field_4 = 0;
		if ( !field_3c4->vfunction6() )
		{
			field_8 = object;
			field_0 = param_1;
			field_10[0].field_4 = object;
			field_10[0].field_8 = 0;
			field_10[0].field_c = 0;
			field_10[0].field_10 = 1;
			field_10[0].field_14 = 0;
			field_10[0].field_18 = 0;
			field_10[0].field_1c = 0;
			field_10[0].field_24 = 0;
			field_10[0].field_25 = 0;
			object->field_34 = object->field_30 = object->field_24.begin();
			const char *name = dc_GetNextMusicName( 0 );
			if ( name )
				fn_0050d9b9( name, 0 );
			*param_2 = 1;
		}
		else
		{
			field_10[0].field_24 = 0;
			field_10[0].field_25 = 0;
			if ( !field_8 )
			{
				field_8 = object;
				object->field_34 = object->field_30 = object->field_24.begin();
				field_0 = param_1;
			}
			// MATCH-ONLY: the name comes back in param_2's own stack slot, as in the original; a
			// local of its own is given param_1's slot.
			const char *&next = (const char *&)param_2;
			fn_0050cc11_type *link = field_8->dc_FindLinkToTrack( param_1, field_2b8, &next, 1 );
			if ( link )
			{
				field_c = object;
				field_10[0].field_c = next;
				field_10[0].field_8 = link;
			}
		}
	}
}

// HYPOTHESIS: a class with a list at +0x08 of elements that start with a name: fn_0050cc11_entry,
// whose list 0x0050d709 searches with it.
class fn_0050d7a1_type
{
public:
	fn_0050de56_element *dc_FindEntryByName( const char *param_1 );

protected:
	char							pad_0[0x8];
	std::list<fn_0050de56_element>	field_8;
};

// FUNCTION: STARFLEETOP 0x0050d709
fn_0050cc11_type *fn_0050cc11_type::dc_FindLinkToTrack( unsigned short track, const char *name, const char **linkName, char allowIndirect )
{
	std::list<fn_0050cc11_entry*>::iterator it;

	for ( it = field_18.begin(); it != field_18.end(); ++it )
	{
		if ( (*it)->field_2 == track )
		{
			fn_0050de56_element *element = ( (fn_0050d7a1_type*)*it )->dc_FindEntryByName( name );
			if ( element )
			{
				*linkName = (const char *)&element->field_0[4];
				return (fn_0050cc11_type*)element->field_0[8];
			}
		}
	}
	if ( allowIndirect )
	{
		for ( it = field_18.begin(); it != field_18.end(); ++it )
		{
			fn_0050de56_element *element = ( (fn_0050d7a1_type*)*it )->dc_FindEntryByName( name );
			if ( element )
			{
				fn_0050cc11_type *next = (*it)->field_18;
				if ( next->dc_FindLinkToTrack( track, (const char *)&element->field_0[4], linkName, 0 ) )
				{
					*linkName = (const char *)&element->field_0[4];
					return (fn_0050cc11_type*)element->field_0[8];
				}
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050d7a1
fn_0050de56_element *fn_0050d7a1_type::dc_FindEntryByName( const char *name )
{
	fn_0050de56_element *result = 0;

	for ( std::list<fn_0050de56_element>::iterator it = field_8.begin(); it != field_8.end(); ++it )
	{
		if ( stricmp( name, (const char *)(*it).field_0 ) == 0 )
		{
			result = &*it;
			break;
		}
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0050d7d8
long fn_0050cb59_object::fn_0050d7d8()
{
	if ( field_c && field_c != field_8 )
		return field_c->field_38;
	return field_0;
}

// FUNCTION: STARFLEETOP 0x0050d7ed
char fn_0050cb59_object::dc_ReadMusicData( void *buffer, unsigned long size, unsigned long *length, long element )
{
	unsigned long read = 0;

	if ( (char)fn_0050d91b( element ) )
	{
		*length = size;
		if ( size > field_10[element].field_1c )
			*length = field_10[element].field_1c;
		if ( !field_10[element].field_0->mSeekSet( field_10[element].field_20 ) )
		{
			field_10[element].field_0 = 0;
			field_10[element].field_4 = 0;
			field_0 = 0xffff;
			field_8 = 0;
			return 0;
		}
		read = field_10[element].field_0->mRead( buffer, *length );
		field_10[element].field_20 += *length;
		field_10[element].field_1c -= *length;
		if ( field_10[element].field_1c == 0 )
		{
			const char *name = dc_GetNextMusicName( element );
			if ( name && fn_0050d9b9( name, element ) )
			{
				unsigned long more = 0;
				buffer = (char *)buffer + *length;
				if ( *length < size )
					more = field_10[element].field_0->mRead( buffer, size - *length );
				read += more;
				*length = size;
				field_10[element].field_20 += more;
				field_10[element].field_1c -= more;
			}
			else
			{
				field_10[element].field_0 = 0;
				field_10[element].field_4 = 0;
				field_0 = 0xffff;
				field_8 = 0;
			}
		}
	}
	if ( read != *length )
	{
		field_10[element].field_0 = 0;
		field_10[element].field_4 = 0;
		field_0 = 0xffff;
		field_8 = 0;
	}
	return read == *length;
}

// FUNCTION: STARFLEETOP 0x0050d8f0
void fn_0050cb59_object::dc_GetMusicFormat( long *rate, long *type, unsigned long *flags, unsigned long *blockSize )
{
	*rate = 22050;
	*type = 3;
	*flags = 1;
	*blockSize = 4;
}

// FUNCTION: STARFLEETOP 0x0050d91b
long fn_0050cb59_object::fn_0050d91b( long param_1 )
{
	assert( param_1 == 0 || param_1 == 1 );
	if ( field_10[param_1].field_4 && field_10[param_1].field_0 )
		return 1;
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050d95c
void fn_0050cb59_object::dc_StopMusic( char param_1 )	// tSndMgr_Miles::vfunction22 calls it when the fade time given is below 0.1
{
	field_2 = 0;
	field_4 = 1;
	if ( param_1 )
	{
		field_10[0].field_24 = 1;
		field_10[1].field_24 = 1;
	}
}

// FUNCTION: STARFLEETOP 0x0050d976
void dc_SkipMusicBytes( tBasicFile *file, unsigned short byteCount )
{
	char buffer[512];

	while ( byteCount )
	{
		unsigned long count = byteCount;
		if ( count > 512 )
			count = 512;
		file->mRead( buffer, count );
		byteCount -= count;
	}
}

// MATCH-ONLY: serve 0x0050d9b9. With the element's file called directly there, VC6 keeps the size 4
// in ebx and spills this; through an inline function each size stays an immediate.
inline unsigned long element_read( fn_0050d91b_element &element, void *buffer, unsigned long size )
{
	return element.field_0->mRead( buffer, size );
}
inline unsigned char element_seek( fn_0050d91b_element &element, long position )
{
	return element.field_0->mSeekSet( position );
}

// FUNCTION: STARFLEETOP 0x0050d9b9
char fn_0050cb59_object::fn_0050d9b9( const char *param_1, unsigned short param_2 )
{
	char id[5] = "1234";
	unsigned long size;
	unsigned long read;
	char path[512];
	char message[512];

	assert( param_2 < 2 );
	fn_007364c0( path, param_1 );
	if ( !strstr( path, "." ) )
		fn_007364d0( path, ".wav" );

	const tSndZipInfoMgr::tSndZipEntry *entry = field_60.dc_FindEntry( path );
	if ( !entry )
	{
		sprintf( message, "Could not open music file: %s\n", param_1 );
		return 0;
	}
	field_10[param_2].field_0 = field_2b4;
	if ( element_seek( field_10[param_2], entry->field_4 ) )
	{
		sprintf( message, "Next Music Played: %s\n", param_1 );
		element_read( field_10[param_2], id, 4 );
		element_read( field_10[param_2], &size, 4 );
		if ( !strcmp( id, "RIFF" ) )
		{
			element_read( field_10[param_2], id, 4 );
			if ( !strcmp( id, "WAVE" ) )
			{
				bool more = true;
				while ( more )
				{
					read = element_read( field_10[param_2], id, 4 );
					read += element_read( field_10[param_2], &size, 4 );
					if ( !strcmp( id, "data" ) )
					{
						field_10[param_2].field_20 = field_10[param_2].field_14 = field_10[param_2].field_0->mFilePos();
						field_10[param_2].field_1c = field_10[param_2].field_18 = size;
						return 1;
					}
					else if ( !strcmp( id, "fmt " ) )
					{
						unsigned short format;
						unsigned short channels;
						unsigned long rate;
						unsigned long bytesPerSec;
						unsigned short blockAlign;
						unsigned short bits;

						element_read( field_10[param_2], &format, 2 );
						element_read( field_10[param_2], &channels, 2 );
						element_read( field_10[param_2], &rate, 4 );
						element_read( field_10[param_2], &bytesPerSec, 4 );
						element_read( field_10[param_2], &blockAlign, 2 );
						element_read( field_10[param_2], &bits, 2 );
						if ( size > 16 )
							dc_SkipMusicBytes( field_10[param_2].field_0, size - 16 );
					}
					else
						dc_SkipMusicBytes( field_10[param_2].field_0, size );
					more = read == 8;
				}
			}
		}
	}
	return 0;
}

// HYPOTHESIS: the list's node allocator, defined below.
int* __stdcall dc_AllocateListNode(int* a, int* b);

// HYPOTHESIS: a class with a list at +0x24 of elements that start with a name, and two of its
// iterators: the one found by name and the one after it. No caller shows which class it is.
class fn_0050dd55_type
{
public:
	void dc_SetCurrentName( const char *param_1 );

protected:
	char									pad_0[0x24];
	std::list<fn_0050de56_element>			field_24;
	std::list<fn_0050de56_element>::iterator	field_30;
	std::list<fn_0050de56_element>::iterator	field_34;
};

// FUNCTION: STARFLEETOP 0x0050dbd4
const char *fn_0050cb59_object::dc_GetNextMusicName( long element )
{
	const char *name;

	for ( ;; )
	{
		if ( field_10[element].field_25 )
		{
			if ( field_4 )
			{
				field_0 = 0xffff;
				field_4 = 0;
			}
			field_8 = 0;
			field_c = 0;
			return 0;
		}
		if ( field_10[element].field_24 )
		{
			name = field_10[element].field_4->dc_FindEndName( field_2b8 );
			if ( name )
			{
				field_10[element].field_25 = 1;
				return name;
			}
		}
		else if ( field_10[element].field_8 )
		{
			field_8 = field_10[element].field_8;
			field_0 = field_8->field_38;
			name = field_10[element].field_c;
			if ( field_c && field_8 != field_c )
			{
				const char *next;
				fn_0050cc11_type *link = field_8->dc_FindLinkToTrack( field_c->field_38, name, &next, 1 );
				if ( link )
				{
					field_10[element].field_8 = link;
					field_10[element].field_c = next;
				}
				else
					assert( 0 );
			}
			else
			{
				field_c = 0;
				field_10[element].field_8 = 0;
				field_10[element].field_c = 0;
			}
			fn_007364c0( field_2b8, name );
			( (fn_0050dd55_type*)field_8 )->dc_SetCurrentName( name );
			field_10[element].field_4 = field_8;
			return name;
		}

		if ( field_2 && !field_10[element].field_24 )
		{
			name = field_10[element].field_4->fn_0050ddad( field_2b8, 1 );
			if ( name )
			{
				fn_007364c0( field_2b8, name );
				return field_2b8;
			}
		}
		name = field_10[element].field_4->dc_StepToNextName();
		if ( name )
		{
			fn_007364c0( field_2b8, name );
			return field_2b8;
		}
		if ( !field_c )
		{
			field_8 = 0;
			field_c = 0;
			return 0;
		}
		fn_0050cc11_type *object = field_c;
		field_8 = object;
		field_0 = object->field_38;
		element = 0;
		field_10[element].field_4 = object;
		field_10[element].field_8 = 0;
		object->field_34 = object->field_30 = object->field_24.begin();
	}
}

// FUNCTION: STARFLEETOP 0x0050dd55
void fn_0050dd55_type::dc_SetCurrentName( const char *name )
{
	assert( name );
	for ( std::list<fn_0050de56_element>::iterator it = field_24.begin(); it != field_24.end(); ++it )
	{
		if ( stricmp( (const char *)(*it).field_0, name ) == 0 )
		{
			field_30 = it;
			field_34 = it;
			++field_34;
			break;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050ddad
const char *fn_0050cc11_type::fn_0050ddad( char *param_1, char param_2 )
{
	for ( std::list<fn_0050de56_element>::iterator it = field_0.begin(); it != field_0.end(); ++it )
	{
		if ( stricmp( (const char *)(*it).field_0, param_1 ) == 0 )
		{
			if ( param_2 )
				( (fn_0050dd55_type*)this )->dc_SetCurrentName( (const char *)&(*it).field_0[4] );
			return (const char *)&(*it).field_0[4];
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050ddf2
const char *fn_0050cc11_type::dc_FindEndName( char *name )
{
	for ( std::list<fn_0050de56_element>::iterator it = field_c.begin(); it != field_c.end(); ++it )
	{
		if ( stricmp( (const char *)(*it).field_0, name ) == 0 )
			return (const char *)&(*it).field_0[4];
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050de25
const char *fn_0050cc11_type::dc_StepToNextName()
{
	if ( field_30 != field_24.end() && field_34 != field_24.end() )
	{
		const char *name = (const char *)&*field_34;
		if ( field_30 != field_34 )
			++field_30;
		field_34 = field_30;
		++field_34;
		return name;
	}
	return 0;
}

// MATCH-ONLY: the library's single-element insert, the header's body written out as a
// specialization so that it has source lines in this unit and calls 0x0050de91 by its name.
// FUNCTION: STARFLEETOP 0x0050de56
template<> std::list<fn_0050de56_element>::iterator std::list<fn_0050de56_element>::insert( iterator _P, const fn_0050de56_element& _X )
{
	_Nodeptr _S = _P._Mynode();
	_Acc::_Prev( _S ) = (_Nodeptr)dc_AllocateListNode( (int*)_S, (int*)_Acc::_Prev( _S ) );
	_S = _Acc::_Prev( _S );
	_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
	allocator.construct( &_Acc::_Value( _S ), _X );
	++_Size;
	return ( iterator( _S ) );
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::list<fn_0050de56_element>::iterator (std::list<fn_0050de56_element>::*g_fn_0050de56)( std::list<fn_0050de56_element>::iterator, const fn_0050de56_element& ) = &std::list<fn_0050de56_element>::insert;

// HYPOTHESIS: a tree-node allocator, as 0x0052090a, for a node of 0x2c bytes.
// FUNCTION: STARFLEETOP 0x0050de91
int* __stdcall dc_AllocateListNode(int* a, int* b)
{
	int* node = (int*)operator new(0x2c);
	node[0] = (int)(a ? a : node);
	node[1] = (int)(b ? b : node);
	return node;
}

// HYPOTHESIS: the list's element here, a name of 16 bytes.
struct fn_0050deb5_name
{
	int field_0[4];
};

// HYPOTHESIS: the node of that list.
struct fn_0050deb5_node
{
	fn_0050deb5_node *next;
	fn_0050deb5_node *prev;
	fn_0050deb5_name value;
};

// MATCH-ONLY: reaches the protected node allocation the original calls (0x0042d9c8).
struct fn_0050deb5_list : public std::list<long>
{
	fn_0050deb5_node *buynode( fn_0050deb5_node *next, fn_0050deb5_node *prev )
	{
		return (fn_0050deb5_node *)_Buynode( (_Nodeptr)next, (_Nodeptr)prev );
	}
};

// FUNCTION: STARFLEETOP 0x0050deb5
const char **fn_0050cec5_Owner::tMember::dc_InsertName( const char **result, const char *pos, char *value )
{
	fn_0050deb5_node *node = (fn_0050deb5_node *)pos;
	node->prev = ( (fn_0050deb5_list *)this )->buynode( node, node->prev );
	node = node->prev;
	node->prev->next = node;
	std::_Construct( &node->value, *(fn_0050deb5_name *)value );
	++( (unsigned int *)this )[2];
	*result = (const char *)node;
	return result;
}
