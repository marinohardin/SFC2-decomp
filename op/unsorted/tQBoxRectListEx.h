//	tQBoxRectListEx.h: name from the RTTI; original file unknown.

#ifndef tQBoxRectListEx_h
#define tQBoxRectListEx_h 1

// HYPOTHESIS: only the default constructor and the destructor the global's startup code uses
// are declared, and the word at +0x08 that 0x00672f80 clears.
class tQBoxRectListEx
{
public:
	tQBoxRectListEx();
	~tQBoxRectListEx();

	char field_00[8];
	int field_08;	// HYPOTHESIS: the count of rectangles
};

#endif	// tQBoxRectListEx_h
