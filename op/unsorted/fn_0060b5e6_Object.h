#ifndef fn_0060b5e6_Object_h
#define fn_0060b5e6_Object_h 1

// HYPOTHESIS: the class of the global at 0x00c3a6b0 is unnamed; its inline constructor clears
// a flag and a dword; its destructor at 0x0060b909 is registered with atexit.
class fn_0060b5e6_Object
{
public:
	fn_0060b5e6_Object() : field_0(false), field_4(0) {}
	~fn_0060b5e6_Object();
	bool field_0;
	long field_4;
};

#endif
