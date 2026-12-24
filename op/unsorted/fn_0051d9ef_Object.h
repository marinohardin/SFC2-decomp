#ifndef fn_0051d9ef_Object_h
#define fn_0051d9ef_Object_h 1

// HYPOTHESIS: the class of 0x0051d9ef is not known (no symbol, no vtable slot, no recorded
// caller); only the byte at +0x0d that it sets is declared, taken to be a flag.
// HYPOTHESIS: 0x0051d9f4, the getter that follows it, belongs to the same class and reads a
// second flag at +0x0e.
struct fn_0051d9ef_Object
{
	char m00[ 0x0d ];
	bool m0d;
	bool m0e;
	void fn_0051d9ef();
	bool fn_0051d9f4();
};

#endif
