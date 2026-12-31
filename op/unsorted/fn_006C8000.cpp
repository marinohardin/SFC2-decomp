// Unit:      unsorted/fn_006C8000.cpp
// Functions: 0x006c83d0 to 0x006c83d0, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <stdlib.h>
#include <string.h>
#include <winsock.h>

#include "unsorted/fn_006c7260_list.h"
#include "unsorted/fn_006c7260_key.h"

fn_006c7260_node *fn_006c7260( fn_006c7260_list *list, int count, fn_006c7260_key *keys );
void fn_006c63b0( int chat, int *request, int *args );
int *fn_006c5870( int chat, const char *channel );
int fn_006c3f80( int chat, int type, void *callback, void *args, void *param, int id, const char *channel, int size );
struct fn_006c6ad0_mode;
fn_006c6ad0_mode *fn_006c6ad0( const char *text, void **params, int count );
void fn_006c6d00( int *flags, fn_006c6ad0_mode *modes );
int fn_006c5910( int chat, const char *channel, int *mode );
void fn_006c5950( int chat, const char *channel, const int *mode );
void fn_006c2320( int chat );
int fn_006c30f0( int *object, const char *format, ... );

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

// FUNCTION: STARFLEETOP 0x006c8cf0
void fn_006c8cf0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	char text[128];

	if ( message->field_24 == 1 )
	{
		char *at = strchr( message->field_20[0], '@' );
		if ( at && list->field_0c )
		{
			list->field_0c( list, inet_addr( at + 1 ), text, list->field_14 );
			strcpy( list->field_260, text );
		}
		fn_006c2320( (int)list );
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

// Unit-local stand-in; the name is not known.
struct fn_006c8dc0_data
{
	int field_00;
	int field_04;
	char **field_08;
	int *field_0c;
	char **field_10;
};

// Unit-local stand-in; the name is not known. The function leaves field_14 unset.
struct fn_006c8dc0_args
{
	int field_00;
	int field_04;
	char *field_08;
	char *field_0c;
	int field_10;
	int field_14;
};

// FUNCTION: STARFLEETOP 0x006c8dc0
void fn_006c8dc0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 != 4 )
		return;

	fn_006c7260_key key;
	memset( &key, 0, sizeof( key ) );
	key.field_00 = 0;
	fn_006c7260_node *node = fn_006c7260( list, 1, &key );
	if ( node && node->field_10 )
	{
		fn_006c8dc0_data *data = (fn_006c8dc0_data *)node->field_1c;

		int size = strlen( message->field_20[1] ) + 1;
		char *first = (char *)malloc( size );
		if ( !first )
			return;
		memcpy( first, message->field_20[1], size );

		int number = atoi( message->field_20[2] );

		size = strlen( message->field_20[3] ) + 1;
		char *second = (char *)malloc( size );
		if ( !second )
		{
			free( first );
			return;
		}
		memcpy( second, message->field_20[3], size );

		int index = data->field_04;
		fn_006c8dc0_args args;
		args.field_00 = 1;
		args.field_04 = index;
		args.field_08 = first;
		args.field_0c = second;
		args.field_10 = number;
		fn_006c3f80( (int)list, 14, node->field_10, &args, node->field_18, node->field_20, 0, sizeof( args ) );

		char **names = (char **)realloc( data->field_08, ( data->field_04 + 1 ) * sizeof( char * ) );
		if ( !names )
		{
			free( first );
			free( second );
			return;
		}
		data->field_08 = names;
		data->field_08[index] = first;

		int *numbers = (int *)realloc( data->field_0c, ( data->field_04 + 1 ) * sizeof( int ) );
		if ( !numbers )
		{
			free( first );
			free( second );
			return;
		}
		data->field_0c = numbers;
		data->field_0c[index] = number;

		char **texts = (char **)realloc( data->field_10, ( data->field_04 + 1 ) * sizeof( char * ) );
		if ( !texts )
		{
			free( first );
			free( second );
		}
		else
		{
			data->field_10 = texts;
			data->field_10[index] = second;
			data->field_04++;
		}
	}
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

// FUNCTION: STARFLEETOP 0x006c9020
void fn_006c9020( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 < 3 )
		return;

	char *channel = message->field_20[1];
	char *text = message->field_20[2];
	char **params = &message->field_20[3];
	int count = message->field_24 - 3;
	fn_006c6ad0_mode *modes = fn_006c6ad0( text, (void **)params, count );
	if ( !modes )
		return;

	int flags[7];
	memset( flags, 0, sizeof( flags ) );
	fn_006c6d00( flags, modes );

	int current[7];
	if ( !fn_006c5910( (int)list, channel, current ) )
	{
		fn_006c5950( (int)list, channel, flags );
		int *events = fn_006c5870( (int)list, channel );
		if ( events && events[6] )
		{
			int args[2];
			args[0] = (int)channel;
			args[1] = (int)flags;
			fn_006c3f80( (int)list, 10, (void *)events[6], args, (void *)events[11], 0, channel, sizeof( args ) );
		}
	}

	fn_006c7260_key key;
	memset( &key, 0, sizeof( key ) );
	key.field_00 = 5;
	key.field_04 = channel;
	fn_006c7260_node *node = fn_006c7260( list, 1, &key );
	if ( node )
	{
		int args[3];
		args[0] = 1;
		args[1] = (int)channel;
		args[2] = (int)flags;
		fn_006c63b0( (int)list, (int *)node, args );
	}

	free( modes );
}

// Unit-local stand-in; the name is not known.
struct fn_006c9140_data
{
	char *field_00;
	char *field_04;
	char *field_08;
	int field_0c;
	char **field_10;
};

// FUNCTION: STARFLEETOP 0x006c9140
void fn_006c9140( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 != 6 )
		return;

	char *name = message->field_20[1];
	fn_006c7260_key keys[2];
	memset( keys, 0, sizeof( keys ) );
	keys[0].field_00 = 4;
	keys[0].field_04 = name;
	keys[1].field_00 = 7;
	keys[1].field_04 = name;
	fn_006c7260_node *node = fn_006c7260( list, 2, keys );
	if ( !node )
		return;

	if ( node->field_00 == 4 )
	{
		fn_006c9140_data *data = (fn_006c9140_data *)node->field_1c;
		char *first = message->field_20[2];
		char *second = message->field_20[5];
		char *third = message->field_20[3];

		data->field_00 = (char *)malloc( strlen( first ) + 1 );
		if ( !data->field_00 )
			return;
		strcpy( data->field_00, first );

		data->field_04 = (char *)malloc( strlen( second ) + 1 );
		if ( !data->field_04 )
			return;
		strcpy( data->field_04, second );

		data->field_08 = (char *)malloc( strlen( third ) + 1 );
		if ( !data->field_08 )
			return;
		strcpy( data->field_08, third );
	}
	else if ( node->field_00 == 7 )
	{
		char *host = message->field_20[3];
		char **data = (char **)node->field_1c;
		// HYPOTHESIS: the text (0x0088848c) is a guess; the string relocation is unverified.
		fn_006c30f0( (int *)list + 6, "MODE %s +b *!*@%s", data[0], host );
		fn_006c63b0( (int)list, (int *)node, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x006c92c0
void fn_006c92c0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 != 3 )
		return;

	char *name = message->field_20[1];
	fn_006c7260_key key;
	memset( &key, 0, sizeof( key ) );
	key.field_00 = 4;
	key.field_04 = name;
	fn_006c7260_node *node = fn_006c7260( list, 1, &key );
	if ( !node )
		return;

	fn_006c9140_data *data = (fn_006c9140_data *)node->field_1c;
	char *text = message->field_20[2];
	// HYPOTHESIS: the delimiter (0x0083bc54) is a guess; the string relocation is unverified.
	char *token = strtok( text, " " );
	while ( token )
	{
		if ( *token == '-' )
			token++;
		if ( *token == '@' || *token == '+' )
			token++;

		char *copy = (char *)malloc( strlen( token ) + 1 );
		if ( !copy )
			return;
		strcpy( copy, token );

		char **grown = (char **)realloc( data->field_10, ( data->field_0c + 1 ) * sizeof( char * ) );
		if ( !grown )
		{
			free( copy );
			return;
		}
		data->field_10 = grown;
		data->field_10[data->field_0c] = copy;
		data->field_0c++;

		token = strtok( NULL, " " );
	}
}

// FUNCTION: STARFLEETOP 0x006c93e0
void fn_006c93e0( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 4;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			fn_006c9140_data *data = (fn_006c9140_data *)node->field_1c;
			int args[7];
			args[0] = data->field_00 != 0;
			args[1] = (int)name;
			args[2] = (int)data->field_00;
			args[3] = (int)data->field_04;
			args[4] = (int)data->field_08;
			args[5] = data->field_0c;
			args[6] = (int)data->field_10;
			fn_006c63b0( (int)list, (int *)node, args );
		}
	}
}

// FUNCTION: STARFLEETOP 0x006c9480
void fn_006c9480( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 >= 3 )
	{
		char *name = message->field_20[1];
		char *text = message->field_20[2];
		fn_006c7260_key key;
		memset( &key, 0, sizeof( key ) );
		key.field_00 = 8;
		key.field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 1, &key );
		if ( node )
		{
			int *data = node->field_1c;
			char **grown = (char **)realloc( (void *)data[1], ( data[0] + 1 ) * sizeof( char * ) );
			if ( grown )
			{
				data[1] = (int)grown;
				int size = strlen( text ) + 1;
				char *copy = (char *)malloc( size );
				if ( copy )
				{
					memcpy( copy, text, size );
					( (char **)data[1] )[data[0]] = copy;
					data[0]++;
				}
			}
		}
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

// FUNCTION: STARFLEETOP 0x006c9630
void fn_006c9630( fn_006c7260_list *list, fn_006c9540_message *message )
{
	if ( message->field_24 == 3 )
	{
		char *name = message->field_20[1];
		fn_006c7260_key keys[2];
		// The original clears only the first of the two keys.
		memset( keys, 0, sizeof( keys[0] ) );
		keys[0].field_00 = 1;
		keys[0].field_04 = name;
		keys[1].field_00 = 5;
		keys[1].field_04 = name;
		fn_006c7260_node *node = fn_006c7260( list, 2, keys );
		if ( node )
		{
			if ( node->field_00 == 1 )
			{
				int args[2];
				args[0] = 0;
				args[1] = (int)name;
				fn_006c63b0( (int)list, (int *)node, args );
			}
			else if ( node->field_00 == 5 )
			{
				int args[3];
				args[0] = 0;
				args[1] = (int)name;
				args[2] = 0;
				fn_006c63b0( (int)list, (int *)node, args );
			}
		}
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
