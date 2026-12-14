//	unsorted/fn_005c799e_Object.h: the object whose constructor is 0x005c799e. Its functions are
//	in unsorted/fn_005C764A.cpp.

#if !defined( fn_005c799e_Object_h )
#define fn_005c799e_Object_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: an object that starts with its lock, holds two settings (50 and 60000) and clears
// a word at +0x20; the class, its member names and the word at +0x1c are not known. The size is
// the members its constructor and destructor (0x005c799e, 0x005c79d4) touch.
class fn_005c799e_Object
{
public:
	fn_005c799e_Object();
	~fn_005c799e_Object();
	void fn_005c7a0d();
	void fn_005c7a4e();
	void fn_005c7baf();
	int fn_005c7bc0();
	int fn_005c7bd8();
	int fn_005c7bf0();

	tOptex field_00;
	int field_14;
	int field_18;
	int field_1c;
	int field_20;
};

typedef char fn_005c799e_Object_size_is_0x24[sizeof(fn_005c799e_Object) == 0x24 ? 1 : -1];

#endif
