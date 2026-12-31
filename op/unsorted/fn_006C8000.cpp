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
int *fn_006c5870( int chat, const char *channel );
int fn_006c3f80( int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size );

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

// FUNCTION: STARFLEETOP 0x006c8430
void fn_006c8430( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 4 )
	{
		char *name = message->field_20[2];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 12;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int *data = node->field_1c;
			int args[5];
			args[0] = 1;
			args[1] = 0;
			args[2] = data[0];
			args[3] = data[1];
			args[4] = 0;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// Unit-local stand-in; the name is not known.
struct fn_006c84b0_args
{
	char *field_00;
	char *field_04;
	char *field_08;
	char *field_0c;
};

// FUNCTION: STARFLEETOP 0x006c84b0
void fn_006c84b0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	fn_006c7260_key search;
	int size;

	if ( message->field_24 != 5 )
		return;

	char *channel = message->field_20[1];
	char *user = message->field_20[2];
	char *name = message->field_20[3];
	char *text = message->field_20[4];

	// HYPOTHESIS: the texts "BCAST" (0x00888484) and "b_" (0x00888480) are guesses; the string
	// relocations are unverified.
	if ( strcmp( name, "BCAST" ) == 0 )
	{
		int *events = fn_006c5870( (int)list, channel );
		if ( !events )
			return;
		if ( !events[10] )
			return;

		fn_006c84b0_args args;
		memset( &args, 0, sizeof( args ) );
		args.field_00 = channel;
		args.field_04 = user;
		while ( *text )
		{
			char *key = strstr( text, "b_" );
			text = key;
			while ( *text && *text != '\\' )
				text++;
			if ( !*text )
				return;
			*text++ = 0;
			char *value = text;
			while ( *text && *text != '\\' )
				text++;
			int saved = *text;
			*text = 0;
			args.field_08 = key;
			args.field_0c = value;
			fn_006c3f80( (int)list, 29, (void *)events[10], &args, (void *)events[11], 0, channel, sizeof( args ) );
			*text = saved;
		}
	}
	else
	{
		memset( &search, 0, sizeof( search ) );
		search.field_00 = 13;
		search.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &search );
		if ( !node )
			return;

		int *data = node->field_1c;
		int count = data[0];
		char **values = (char **)malloc( count * sizeof( char * ) );
		if ( !values )
			return;

		for ( int i = 0; i < count; i++ )
		{
			values[i] = fn_006c83d0( text, &size );
			if ( values[i] )
				text += size;
		}

		if ( data[3] )
		{
			char *key;
			while ( ( key = fn_006c83d0( text, &size ) ) != 0 )
			{
				text += size;
				char *value = fn_006c83d0( text, &size );
				if ( !value )
				{
					free( key );
					break;
				}
				text += size;

				void *grown = realloc( (void *)data[1], ( count + 1 ) * sizeof( char * ) );
				if ( grown )
				{
					data[1] = (int)grown;
					grown = realloc( values, ( count + 1 ) * sizeof( char * ) );
					if ( grown )
					{
						values = (char **)grown;
						( (char **)data[1] )[count] = key;
						values[count] = value;
						count++;
					}
					else
					{
						free( key );
						free( value );
					}
				}
				else
				{
					free( key );
					free( value );
				}
			}
			data[0] = count;
		}

		int args[6];
		args[0] = 1;
		args[1] = (int)channel;
		args[2] = (int)user;
		args[3] = count;
		args[4] = data[1];
		args[5] = (int)values;
		if ( !data[2] )
			fn_006c63b0( (int)list, (int *)node, args );
		else
			fn_006c3f80( (int)list, 31, (void *)( (int *)node )[4], args, (void *)( (int *)node )[6], ( (int *)node )[8], 0, sizeof( args ) );

		for ( int j = 0; j < count; j++ )
			free( values[j] );
		free( values );
	}
}

// FUNCTION: STARFLEETOP 0x006c8800
void fn_006c8800( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 4 )
	{
		char *channel = message->field_20[1];
		char *name = message->field_20[2];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 13;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int *data = node->field_1c;
			int args[6];
			args[0] = 1;
			args[1] = (int)channel;
			args[2] = 0;
			args[3] = data[0];
			args[4] = data[1];
			args[5] = 0;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c8890
void fn_006c8890( fn_006c7260_list *list, fn_006c9540_message *message )
{
	fn_006c7260_key search;
	int size;

	if ( message->field_24 != 4 )
		return;

	char *channel = message->field_20[1];
	char *name = message->field_20[2];
	char *text = message->field_20[3];

	// HYPOTHESIS: the texts "BCAST" (0x00888484) and "b_" (0x00888480) are guesses, as in
	// 0x006c84b0; the string relocations are unverified.
	if ( strcmp( name, "BCAST" ) == 0 )
	{
		int *events = fn_006c5870( (int)list, channel );
		if ( !events )
			return;
		if ( !events[10] )
			return;

		fn_006c84b0_args args;
		memset( &args, 0, sizeof( args ) );
		args.field_00 = channel;
		args.field_04 = 0;
		while ( *text )
		{
			char *key = strstr( text, "b_" );
			text = key;
			while ( *text && *text != '\\' )
				text++;
			if ( !*text )
				return;
			*text++ = 0;
			char *value = text;
			while ( *text && *text != '\\' )
				text++;
			int saved = *text;
			*text = 0;
			args.field_08 = key;
			args.field_0c = value;
			fn_006c3f80( (int)list, 29, (void *)events[10], &args, (void *)events[11], 0, channel, sizeof( args ) );
			*text = saved;
		}
	}
	else
	{
		memset( &search, 0, sizeof( search ) );
		search.field_00 = 14;
		search.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &search );
		if ( !node )
			return;

		int *data = node->field_1c;
		int count = data[0];
		char **values;
		char *key;
		char *value;
		if ( count )
		{
			values = (char **)malloc( count * sizeof( char * ) );
			if ( !values )
				return;

			for ( int i = 0; i < count; i++ )
			{
				values[i] = fn_006c83d0( text, &size );
				if ( values[i] )
					text += size;
			}

			if ( data[2] )
			{
				while ( ( key = fn_006c83d0( text, &size ) ) != 0 )
				{
					text += size;
					value = fn_006c83d0( text, &size );
					if ( !value )
					{
						free( key );
						break;
					}
					text += size;

					void *grown = realloc( (void *)data[1], ( count + 1 ) * sizeof( char * ) );
					if ( grown )
					{
						data[1] = (int)grown;
						grown = realloc( values, ( count + 1 ) * sizeof( char * ) );
						if ( grown )
						{
							values = (char **)grown;
							( (char **)data[1] )[count] = key;
							values[count] = value;
							count++;
						}
						else
						{
							free( key );
							free( value );
						}
					}
					else
					{
						free( key );
						free( value );
					}
				}
				data[0] = count;
			}
		}
		else
		{
			char **keys = 0;
			values = 0;
			count = 0;
			while ( 1 )
			{
				key = fn_006c83d0( text, &size );
				if ( !key )
					break;
				text += size;
				value = fn_006c83d0( text, &size );
				if ( !value )
				{
					free( key );
					break;
				}
				text += size;

				char **newKeys = (char **)realloc( keys, ( count + 1 ) * sizeof( char * ) );
				char **newValues = (char **)realloc( values, ( count + 1 ) * sizeof( char * ) );
				if ( !newKeys || !newValues )
				{
					// the original goes on with the freed arrays here; kept
					free( key );
					free( value );
					while ( count-- )
					{
						free( keys[count] );
						free( values[count] );
					}
					if ( newKeys )
						free( newKeys );
					else
						free( keys );
					if ( newValues )
						free( newValues );
					else
						free( values );
				}
				keys = newKeys;
				values = newValues;
				keys[count] = key;
				values[count] = value;
				count++;
			}
			data[0] = count;
			data[1] = (int)keys;
		}

		int args[6];
		args[0] = 1;
		args[1] = (int)channel;
		args[2] = 0;
		args[3] = count;
		args[4] = data[1];
		args[5] = (int)values;
		fn_006c63b0( (int)list, (int *)node, args );

		for ( int j = 0; j < count; j++ )
			free( values[j] );
		free( values );
	}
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
