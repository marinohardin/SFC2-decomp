// Unit:      unsorted/tBasicFileCache.cpp
// Functions: 0x0050ba41 to 0x0050bc96, 8 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>
#include <string.h>

#include "Tiger/tbasic.h"

#include "unsorted/tBasicFileCache.h"

void fn_0050baa5(void *entry);
void *fn_0050bc1d(void *prev);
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

// FUNCTION: STARFLEETOP 0x0050bacb
unsigned long tBasicFileCache::mRead( void *buffer, unsigned long size )
{
	char *dest = (char *) buffer;
	unsigned long read = 0;
	assert( dest );
	if ( !field_0008 )
		return 0;
	while ( size )
	{
		assert( field_000c <= *(unsigned long *)( (char *) field_0008 + 0x04 ) );
		if ( field_000c == *(unsigned long *)( (char *) field_0008 + 0x04 ) )
		{
			void *next = *(void **)( (char *) field_0008 + 0x10 );
			if ( !next )
				break;
			field_000c = 0;
			field_0008 = next;
		}
		unsigned long count = *(unsigned long *)( (char *) field_0008 + 0x04 ) - field_000c;
		if ( size <= count )
			count = size;
		memcpy( dest, *(char **)( (char *) field_0008 + 0x08 ) + field_000c, count );
		read += count;
		field_000c += count;
		dest += count;
		size -= count;
		field_0010 += count;
	}
	return read;
}

// FUNCTION: STARFLEETOP 0x0050bb75
unsigned long tBasicFileCache::mWrite( const void *buffer, unsigned long size )
{
	const char *src = (const char *) buffer;
	unsigned long written = 0;
	assert( src );
	if ( !field_0008 )
		return 0;
	while ( size )
	{
		if ( field_000c == *(unsigned long *) field_0008 )
		{
			field_000c = 0;
			void *next = *(void **)( (char *) field_0008 + 0x10 );
			if ( !next )
			{
				field_0008 = fn_0050bc1d( field_0008 );
				if ( !field_0008 )
					break;
			}
			else
				field_0008 = next;
		}
		unsigned long count = *(unsigned long *) field_0008 - field_000c;
		if ( size <= count )
			count = size;
		memcpy( *(char **)( (char *) field_0008 + 0x08 ) + field_000c, src, count );
		written += count;
		src += count;
		*(unsigned long *)( (char *) field_0008 + 0x04 ) += count;
		field_000c += count;
		size -= count;
		field_0010 += count;
	}
	return written;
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

// HYPOTHESIS: the original enters the loop at its test and keeps position in esi; this uses edx.
// FUNCTION: STARFLEETOP 0x0050bc96
unsigned char tBasicFileCache::mSeekSet( long position )
{
	long start = position;
	char *block = (char *) field_0004;
	if ( !block )
		return 0;
	while ( (unsigned long) position > *(unsigned long *)( block + 0x04 ) )
	{
		position -= *(unsigned long *)( block + 0x04 );
		block = *(char **)( block + 0x10 );
		if ( !block )
			return 0;
	}
	field_0008 = block;
	field_000c = position;
	field_0010 = start;
	return 1;
}
