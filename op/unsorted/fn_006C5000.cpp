// Unit:      unsorted/fn_006C5000.cpp
// Functions: 0x006c5090 to 0x006c5f10, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

void fn_006c3a90(int *entry);
void fn_006c5a10(int chat, const char *channel);

// HYPOTHESIS: callback arguments are packed in 32-bit slots followed by a user parameter.
// FUNCTION: STARFLEETOP 0x006c5090
void fn_006c5090(int chat, int *entry)
{
	int param = entry[3];
	switch (entry[0]) {
	case 0:
	case 1: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int))entry[1])(chat, args[0], param);
		break;
	}
	case 4:
	case 24:
	case 25: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 7:
	case 15: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 12:
	case 13: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int))entry[1])(chat, args[0], param);
		break;
	}
	case 16: {
		int *args = (int *)entry[2];
		void (*callback)(int, int, int, int) = (void (*)(int, int, int, int))entry[1];
		fn_006c5a10(chat, (const char *)args[1]);
		callback(chat, args[0], args[1], param);
		break;
	}
	case 2:
	case 6:
	case 8:
	case 17: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 5:
	case 11:
	case 18:
	case 27: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], param);
		break;
	}
	case 21: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], args[5], args[6], param);
		break;
	}
	case 3:
	case 9:
	case 10:
	case 26: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int))entry[1])(chat, args[0], args[1], param);
		break;
	}
	case 19:
	case 22:
	case 28:
	case 29: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], param);
		break;
	}
	case 14:
	case 20:
	case 23:
	case 30: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], param);
		break;
	}
	case 31: {
		int *args = (int *)entry[2];
		((void (*)(int, int, int, int, int, int, int, int))entry[1])(chat, args[0], args[1], args[2], args[3], args[4], args[5], param);
		break;
	}
	}
	fn_006c3a90(entry);
}
