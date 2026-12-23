//	fn_0054b3b5_Vec.h: the vector 0x0054b3b5 destroys.
// Evidence:  its own functions (original class unknown)

#ifndef fn_0054b3b5_Vec_h
#define fn_0054b3b5_Vec_h 1

// HYPOTHESIS: container clear of 0xd0-byte elements with a virtual destructor; names are placeholders.
class fn_0054b3b5_Elem
{
public:
	virtual ~fn_0054b3b5_Elem();
	char pad[0xcc];
};

class fn_0054b3b5_Vec
{
public:
	void fn_0054b3b5();
	int m0;
	fn_0054b3b5_Elem* m4;
	fn_0054b3b5_Elem* m8;
	fn_0054b3b5_Elem* mc;
};

#endif // fn_0054b3b5_Vec_h
