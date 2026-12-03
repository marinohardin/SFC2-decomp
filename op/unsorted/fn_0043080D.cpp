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
