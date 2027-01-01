#include <string.h>
#include <new>

#include "unsorted/c_004308b2.h"
#include "unsorted/fn_00430837_owner.h"

// HYPOTHESIS: g_008f59c0 heads a singly linked list whose blocks start with the next pointer.
extern void** g_008f59c0;
extern int g_008f59bc;

void fn_00430885( void** block );

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x00430801
void fn_00430801()
{
	atexit( fn_004bd431 );
}

// Appends the block to the list whose head and tail the entry holds, and counts it.
// HYPOTHESIS: the original keeps the zero it compares and stores in edx; this compares with an
// immediate and clears with and.
// FUNCTION: STARFLEETOP 0x0043080d
void c_004308b2::fn_0043080d( c_008f5b40_entry *entry )
{
	g_008f59bc++;
	mPrev = entry->field_4;
	if (entry->field_0 == 0)
	{
		entry->field_0 = this;
		entry->field_4 = this;
	}
	else
	{
		entry->field_4 = this;
		mPrev->mNext = this;
	}
	mNext = 0;
}

// HYPOTHESIS: takes the block this off the list the entry holds, uncounts it and frees it.
// FUNCTION: STARFLEETOP 0x00430837
void fn_00430837_owner::fn_00430837( void * list )
{
	c_004308b2 *block = (c_004308b2*)this;
	c_008f5b40_entry *entry = (c_008f5b40_entry*)list;
	g_008f59bc--;
	if (block == entry->field_0)
		entry->field_0 = block->mNext;
	if (block == entry->field_4)
		entry->field_4 = block->mPrev;
	fn_00430885( (void**)block );
}

// FUNCTION: STARFLEETOP 0x0043085e
void fn_0043085e()
{
	while (g_008f59c0)
	{
		void** next = (void**)*g_008f59c0;
		delete g_008f59c0;
		g_008f59c0 = next;
	}
	g_008f59bc = 0;
}

// HYPOTHESIS: word 0 of a block is the next pointer and word 1 the previous one; unlinks it and
// puts it on the g_008f59c0 list.
// FUNCTION: STARFLEETOP 0x00430885
void fn_00430885( void** block )
{
	if (block)
	{
		if (block[1])
			*(void**)block[1] = block[0];
		if (block[0])
			((void**)block[0])[1] = block[1];
		block[0] = g_008f59c0;
		g_008f59c0 = block;
	}
}

// HYPOTHESIS: takes the first free block that is large enough off the g_008f59c0 list, or allocates
// one, and copies the buffer into it.
// FUNCTION: STARFLEETOP 0x004308b2
c_004308b2 *fn_004308b2( int size, unsigned char *buffer )
{
	c_004308b2 *prev = 0;
	c_004308b2 *block = (c_004308b2*)g_008f59c0;
	while (block)
	{
		if (block->mSize >= (unsigned int)size)
		{
			if (!prev)
				g_008f59c0 = (void**)block->mNext;
			else
				prev->mNext = block->mNext;
			break;
		}
		prev = block;
		block = block->mNext;
	}
	if (!block)
	{
		block = (c_004308b2*)operator new(size + sizeof(c_004308b2));
		if (!block)
			return 0;
		block->mAlloc = size;
	}
	block->mSize = size;
	if (buffer)
		memcpy(block + 1, buffer, size);
	block->mNext = 0;
	block->mPrev = 0;
	return block;
}

// HYPOTHESIS: takes a list head in ecx, so probably a member of an unidentified class whose
// word 0 is that head; written __fastcall. Empties the list, then frees the g_008f59c0 list.
// FUNCTION: STARFLEETOP 0x00430922
void __fastcall fn_00430922( void** head )
{
	while (*head)
	{
		void** block = (void**)*head;
		*head = *block;
		fn_00430885( block );
	}
	fn_0043085e();
}
