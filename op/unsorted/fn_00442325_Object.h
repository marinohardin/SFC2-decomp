//	fn_00442325_Object.h: the object whose stored requests 0x00442325 works through.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00442325_Object_h
#define fn_00442325_Object_h 1

#include <vector>

// HYPOTHESIS: the symbol table gives 0x00442325 no class and no caller is known; only the members
// it uses are declared. The erase it calls is that of a vector of void pointers.
class fn_00442325_Object
{
public:
	// HYPOTHESIS: an element of the vector: two IDs, an amount to compare with, and the direction.
	struct Data
	{
		int field_0x0;
		int field_0x4;
		int field_0x8;
		bool field_0xc;
	};
	void fn_00442325();

	char m_pad0[0x4];
	int field_0x4;
	int field_0x8;
	std::vector<void*> field_0xc;
};

#endif	// fn_00442325_Object_h
