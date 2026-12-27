// Unit:      unsorted/fn_0050BCC7.cpp
// Functions: 0x0050bcc7 to 0x0050bed3, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <stdlib.h>
#include <string.h>

#include "unsorted/tSndMgr_Miles.h"
#include "unsorted/tBasicFileCache.h"

void fn_0050baa5( void* entry );
void* fn_0050bc1d( void* prev );

// HYPOTHESIS: the blocks of unsorted/tBasicFileCache.h, as far as these functions read them.
struct fn_0050bcd4_block
{
	long field_0;
	long field_4;	// bytes used
	char pad_0008[0x8];
	fn_0050bcd4_block* field_10;	// the next block
	long field_14;
	char field_18;
	long field_1c;
};

struct fn_0050bcd4_entry
{
	fn_0050bcd4_block* field_0;
	long field_4;
};

// FUNCTION: STARFLEETOP 0x0050bcc7
fn_0050bcd4_object::fn_0050bcd4_object()
{
	field_0 = 0;
	field_4 = 0;
	field_8 = 0;
}

// FUNCTION: STARFLEETOP 0x0050bcd4
fn_0050bcd4_object::~fn_0050bcd4_object()
{
	if ( field_0 )
	{
		field_8 = 1;
		fn_0050bed3();
		delete field_0;
		field_0 = 0;
	}
	field_4 = 0;
}

// FUNCTION: STARFLEETOP 0x0050bcf6
char fn_0050bcd4_object::fn_0050bcf6( long param_1 )
{
	if ( (unsigned long)param_1 < field_4 )
	{
		fn_0050bcd4_entry* entry = field_0[ param_1 ];
		if ( entry )
		{
			fn_0050bcd4_block* block = entry->field_0;
			if ( block && ( ( !block->field_18 && !block->field_1c ) || field_8 ) )
			{
				delete entry;
				fn_0050baa5( block );
				field_0[ param_1 ] = 0;
				return 1;
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050bd4a
long fn_0050bcd4_object::fn_0050bd4a( long param_1 )
{
	long size = 0;
	if ( (unsigned long)param_1 >= field_4 )
		return 0;
	fn_0050bcd4_entry* entry = field_0[ param_1 ];
	if ( !entry )
		return 0;
	for ( fn_0050bcd4_block* block = entry->field_0; block; block = block->field_10 )
		size += block->field_4;
	return size;
}

// FUNCTION: STARFLEETOP 0x0050bd71
tBasicFileCache* fn_0050bcd4_object::fn_0050bd71( long param_1 )
{
	if ( (unsigned long)param_1 < field_4 )
	{
		fn_0050bcd4_entry* entry = field_0[ param_1 ];
		if ( entry )
		{
			fn_0050bcd4_block* block = entry->field_0;
			if ( !block->field_18 )
			{
				tBasicFileCache* file = new tBasicFileCache;
				if ( file )
				{
					block->field_1c++;
					file->field_0016 = 0;
					file->field_0015 = 1;
					file->field_0004 = block;
					file->field_0008 = block;
					file->field_0014 = 1;
					return file;
				}
			}
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050bdc4
tBasicFileCache* fn_0050bcd4_object::fn_0050bdc4( long param_1, long param_2 )
{
	if ( (unsigned long)param_1 >= field_4 )
	{
		unsigned long length;
		if ( (unsigned long)param_1 < 50 )
			length = 100;
		else
			length = param_1 * 2;
		fn_0050bcd4_entry** table = (fn_0050bcd4_entry**)realloc( field_0, length * sizeof( fn_0050bcd4_entry* ) );
		if ( !table )
			return 0;
		memset( table + field_4, 0, ( length - field_4 ) * sizeof( fn_0050bcd4_entry* ) );
		field_0 = table;
		field_4 = length;
	}
	else
	{
		fn_0050bcf6( param_1 );
		fn_0050bcd4_entry* old = field_0[ param_1 ];
		if ( old )
		{
			fn_0050bcd4_block* used = old->field_0;
			if ( used && ( used->field_18 || used->field_1c ) )
				return 0;
		}
	}
	fn_0050bcd4_entry* entry = (fn_0050bcd4_entry*)malloc( sizeof( fn_0050bcd4_entry ) );
	if ( entry )
	{
		memset( entry, 0, sizeof( fn_0050bcd4_entry ) );
		fn_0050bcd4_block* block = (fn_0050bcd4_block*)fn_0050bc1d( 0 );
		if ( !block )
		{
			delete entry;
			return 0;
		}
		tBasicFileCache* file = new tBasicFileCache;
		if ( file )
		{
			block->field_18 = 1;
			entry->field_0 = block;
			entry->field_4 = param_2;
			field_0[ param_1 ] = entry;
			file->field_0015 = 0;
			file->field_0004 = block;
			file->field_0008 = block;
			file->field_0016 = 1;
			file->field_0014 = 1;
			return file;
		}
		fn_0050baa5( block );
		delete entry;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x0050bed3
void fn_0050bcd4_object::fn_0050bed3()
{
	for ( unsigned long i = 0; i < field_4; i++ )
		fn_0050bcf6( i );
}
