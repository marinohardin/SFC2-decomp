//	fn_0074d41f_Object.h: the unnamed class whose out-of-line constructor is 0x0074d41f.
// Evidence:  the dynamic initializers of its globals call 0x0074d41f (original class unknown)

#ifndef fn_0074d41f_Object_h
#define fn_0074d41f_Object_h 1

// HYPOTHESIS: its globals are registered with atexit, so it has a destructor; where that
// destructor is, and the class's name and members, are not known.
class fn_0074d41f_Object
{
public:
	fn_0074d41f_Object();
	~fn_0074d41f_Object();
};

#endif	// fn_0074d41f_Object_h
