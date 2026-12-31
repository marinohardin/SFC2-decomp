// Unit:      unsorted/fn_006C8000.cpp
// Functions: 0x006c83d0 to 0x006c83d0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

#include "unsorted/fn_006c7260_list.h"
#include "unsorted/fn_006c7260_key.h"

fn_006c7260_node *fn_006c7260( fn_006c7260_list *list, int count, fn_006c7260_key *keys );
void fn_006c63b0( int chat, int *request, int *args );

// Unit-local stand-in; the name is not known.
struct fn_006c9540_message
{
	char field_00[0x20];
	char **field_20;
	int field_24;
};

// FUNCTION: STARFLEETOP 0x006c83d0
char* fn_006c83d0( const char* path, int* pSize )
{
	if ( path && *path == '\\' )
	{
		path++;
		int length = 0;
		while ( path[length] && path[length] != '\\' )
			length++;
		char* copy = (char*)malloc( length + 1 );
		if ( copy )
		{
			memcpy( copy, path, length );
			copy[length] = 0;
			*pSize = length + 1;
			return copy;
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006c8d80
void fn_006c8d80( fn_006c7260_list *list )
{
	fn_006c7260_key key;
	memset( &key, 0, sizeof( key ) );
	key.field_00 = 0;
	fn_006c7260_node *node = fn_006c7260( list, 1, &key );
	if ( node )
		*node->field_1c = 1;
}

// FUNCTION: STARFLEETOP 0x006c8fb0
void fn_006c8fb0( fn_006c7260_list *list )
{
	fn_006c7260_key key;
	memset( &key, 0, sizeof( key ) );
	key.field_00 = 0;
	fn_006c7260_node *node = fn_006c7260( list, 1, &key );
	if ( node )
	{
		int *data = node->field_1c;
		int args[5];
		args[0] = 1;
		args[1] = data[1];
		args[2] = data[2];
		args[4] = data[3];
		args[3] = data[4];
		fn_006c63b0( (int)list, (int *)node, args );
	}
}

// FUNCTION: STARFLEETOP 0x006c9540
void fn_006c9540( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 8;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int *data = node->field_1c;
			int args[4];
			args[0] = 1;
			args[1] = (int)name;
			args[2] = data[0];
			args[3] = data[1];
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c95c0
void fn_006c95c0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 2 )
	{
		char *name = message->field_20[0];
		if ( stricmp( list->field_160, name ) )
			strcpy( list->field_160, name );
		list->field_04 = 0;
		list->field_00 = 1;
		if ( list->field_10 )
			list->field_10( list, 1, list->field_14 );
	}
}

// FUNCTION: STARFLEETOP 0x006c96e0
void fn_006c96e0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 1;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int args[2];
			args[0] = 0;
			args[1] = (int)name;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c9750
void fn_006c9750( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 1;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int args[2];
			args[0] = 0;
			args[1] = (int)name;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c97c0
void fn_006c97c0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 1;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int args[2];
			args[0] = 0;
			args[1] = (int)name;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c9830
void fn_006c9830( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 1;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int args[2];
			args[0] = 0;
			args[1] = (int)name;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c98a0
void fn_006c98a0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 1;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int args[2];
			args[0] = 0;
			args[1] = (int)name;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c9910
void fn_006c9910( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 1;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int args[2];
			args[0] = 0;
			args[1] = (int)name;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}
