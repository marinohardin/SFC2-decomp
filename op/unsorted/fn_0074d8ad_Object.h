//	fn_0074d8ad_Object.h: the unnamed class whose out-of-line constructor is 0x0074d8ad.
// Evidence:  the dynamic initializers of its globals call 0x0074d8ad (original class unknown)

#ifndef fn_0074d8ad_Object_h
#define fn_0074d8ad_Object_h 1

// HYPOTHESIS: the global at 0x00c3a6a0 is of an unnamed class; its constructor 0x0074d8ad and destructor 0x0074da2e (atexit) are out of line.
class fn_0074d8ad_Object
{
public:
	fn_0074d8ad_Object();
	~fn_0074d8ad_Object();
};

#endif	// fn_0074d8ad_Object_h
