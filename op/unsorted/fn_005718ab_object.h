//	fn_005718ab_object.h: the object whose deleting destructor is 0x005718ab.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005718ab_object_h
#define fn_005718ab_object_h 1

// HYPOTHESIS: the body of a scalar deleting destructor, written as a function: 0x0056eee7 is the
// destructor body, flag bit 0 asks for operator delete.
class fn_005718ab_object {
public:
	void fn_0056eee7();
	fn_005718ab_object* fn_005718ab(unsigned char flags);
};

#endif // fn_005718ab_object_h
