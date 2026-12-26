// Unit:      unsorted/fn_006C6000.cpp
// Functions: 0x006c6000 to 0x006c6e10, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

unsigned long fn_006bf540();
void fn_006c6040(int chat, int *request);

// FUNCTION: STARFLEETOP 0x006c6000
void fn_006c6000(int chat)
{
	unsigned long now = fn_006bf540();
	int *next;
	for (int *request = (int *)((int *)chat)[0x384 / 4]; request; request = next) {
		next = (int *)request[9];
		if (now > (unsigned long)request[1])
			fn_006c6040(chat, request);
	}
}
