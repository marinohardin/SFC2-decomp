// Unit:      unsorted/fn_00730000.cpp
// Functions: 0x007301b0 to 0x00730f10, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: each 64K page has a descriptor at +0x10, and the
// byte immediately preceding a block indexes a table of free lists.
// FUNCTION: STARFLEETOP 0x00730340
void __fastcall fn_00730340(char *block)
{
	char *page = (char *)((unsigned long)block & 0xffff0000) + 0x10;
	char **head = (char **)(*(char **)page + 0x1fc) + (unsigned char)block[-1];
	*(char **)block = *head;
	*head = block;
	--*(unsigned short *)(page + 8);
}
