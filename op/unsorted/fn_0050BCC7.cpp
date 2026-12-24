// Unit:      unsorted/fn_0050BCC7.cpp
// Functions: 0x0050bcc7 to 0x0050bed3, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tSndMgr_Miles.h"

void fn_0050baa5( void* entry );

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
};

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
