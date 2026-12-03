// HYPOTHESIS: six pairs of a key and a value.
extern int g_00842c40[6][2];

// FUNCTION: STARFLEETOP 0x00458780
int* fn_00458780(int key)
{
	for (int i = 0; i < 6; i++) {
		if (g_00842c40[i][0] == key)
			return &g_00842c40[i][1];
	}
	return 0;
}
