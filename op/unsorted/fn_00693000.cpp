// Unit:      unsorted/fn_00693000.cpp
// Functions: 0x00693020 to 0x00693020, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

void fn_006728c0();
void fn_006728d0();

// FUNCTION: STARFLEETOP 0x00693020
int fn_00693020( char *a, char *b, int c )
{
	UINT type;
	switch ( c )
	{
	case 1:
		type = MB_ICONWARNING | MB_OKCANCEL;
		break;
	case 2:
		type = MB_ICONQUESTION | MB_YESNO;
		break;
	case 3:
		type = MB_ICONQUESTION | MB_YESNOCANCEL;
		break;
	case 0:
		type = MB_ICONWARNING;
		break;
	default:
		type = MB_ICONWARNING;
		break;
	}
	fn_006728c0();
	int answer = MessageBoxA( 0, b, a, type );
	fn_006728d0();
	switch ( answer )
	{
	case IDOK:
		return 0;
	case IDCANCEL:
		return 1;
	case IDYES:
		return 2;
	case IDNO:
		return 3;
	}
	// MATCH-ONLY: read as volatile, so that VC6 reads the argument from the stack again, as the
	// original does; with a plain read it keeps it in a second saved register.
	return *(volatile int *)&c;
}
