//	fn_006166c0_Name.h: the name record STARFLEETOP 0x006166c0 fills in.

#ifndef fn_006166c0_Name_h
#define fn_006166c0_Name_h 1

// HYPOTHESIS: the layout of DirectPlay's DPNAME (size, flags left unwritten, short and long
// name).
struct fn_006166c0_Name
{
	unsigned long fSize;
	unsigned long fFlags;
	const char* fShortName;
	const char* fLongName;
};

#endif	// fn_006166c0_Name_h
