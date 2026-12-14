// Unit:      unsorted/tBasicFileCache.cpp
// Functions: 0x0050ba41 to 0x0050bc96, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/tBasicFileCache.h"

void fn_0050baa5(void *entry);

// FUNCTION: STARFLEETOP 0x0050ba75
unsigned char tBasicFileCache::mEOF( void )
{
	if ( field_0008 )
	{
		// HYPOTHESIS: the block's next link is at +0x10 and its used length at +0x04, as in the
		// entries fn_0050bc1d allocates.
		void *next = *(void **)( (char *) field_0008 + 0x10 );
		if ( next )
		{
			fn_0050baa5( next );
			*(void **)( (char *) field_0008 + 0x10 ) = 0;
		}
		*(unsigned long *)( (char *) field_0008 + 0x04 ) = field_000c;

		return 1;
	}

	return 0;
}

// HYPOTHESIS: frees a singly linked list of the file cache's entries; each entry owns the
// block at +0x08 and links to the next at +0x10. The entry's type has no known name, so the
// two fields are read by offset.
// FUNCTION: STARFLEETOP 0x0050baa5
void fn_0050baa5(void *entry)
{
    while (entry)
    {
        void *next = *(void **)((char *)entry + 0x10);
        delete *(void **)((char *)entry + 0x08);
        delete entry;
        entry = next;
    }
}

// HYPOTHESIS: allocates an entry with its 0x200-byte block and, given a previous entry,
// links it in directly after that one (previous at +0x0c, next at +0x10).
// FUNCTION: STARFLEETOP 0x0050bc1d
void *fn_0050bc1d(void *prev)
{
    char *entry = (char *)malloc(0x20);
    if (entry)
    {
        void *block = malloc(0x200);
        *(void **)(entry + 0x08) = block;
        if (!block)
        {
            delete (void *)entry;
            return 0;
        }
        *(int *)entry = 0x200;
        *(int *)(entry + 0x04) = 0;
        *(void **)(entry + 0x0c) = prev;
        *(void **)(entry + 0x10) = 0;
        *(int *)(entry + 0x14) = 0;
        *(char *)(entry + 0x18) = 0;
        *(int *)(entry + 0x1c) = 0;
        if (prev)
        {
            if (*(void **)((char *)prev + 0x10))
            {
                *(void **)(entry + 0x10) = *(void **)((char *)prev + 0x10);
                *(void **)(*(char **)((char *)prev + 0x10) + 0x0c) = entry;
            }
            *(void **)((char *)prev + 0x10) = entry;
        }
    }
    return entry;
}

// FUNCTION: STARFLEETOP 0x0050bc84
unsigned long tBasicFileCache::mFileSize( void )
{
	unsigned long size = 0;
	for ( char *block = (char *) field_0004; block; block = *(char **)( block + 0x10 ) )
	{
		size += *(unsigned long *)( block + 0x04 );
	}
	return size;
}

// FUNCTION: STARFLEETOP 0x0050bc96
unsigned char tBasicFileCache::mSeekSet( long position )
{
	char *block = (char *) field_0004;
	long start = position;
	for ( ;; )
	{
		if ( !block )
		{
			return 0;
		}
		unsigned long used = *(unsigned long *)( block + 0x04 );
		if ( (unsigned long) position <= used )
		{
			break;
		}
		block = *(char **)( block + 0x10 );
		position -= used;
	}
	field_0008 = block;
	field_000c = position;
	field_0010 = start;
	return 1;
}
