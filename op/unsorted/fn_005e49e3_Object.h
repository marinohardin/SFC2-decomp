//	fn_005e49e3_Object.h: the object 0x005e49e3 constructs, the first part of the map panel's queue.
// Evidence:  shape (original name and file unknown)

#ifndef fn_005e49e3_Object_h
#define fn_005e49e3_Object_h 1

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the symbol table gives no class for this constructor; the four words' types are not
// known.
class fn_005e49e3_Object {
public:
	fn_005e49e3_Object();
	void fn_005e4a01(int param_1, long param_2, int param_3, int param_4, long param_5);
	void fn_005e4a5f(int param_1);
	void fn_005e4a68(int param_1);
	void fn_005e4a72(int param_1);
	int m_00;
	int m_04;
	int m_08;
	int m_0c;
	tHexPoint m_10;
};

#endif
