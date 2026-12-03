// HYPOTHESIS: g_008f59c0 heads a singly linked list whose blocks start with the next pointer.
extern void** g_008f59c0;
extern int g_008f59bc;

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
