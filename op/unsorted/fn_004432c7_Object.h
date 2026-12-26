//	fn_004432c7_Object.h: the object 0x00442c87, 0x004432c7 and 0x00443333 run on.

#ifndef fn_004432c7_Object_h
#define fn_004432c7_Object_h 1

#include <vector>

class tIndividualShipSystem;

// HYPOTHESIS: the symbol table gives 0x004432c7 and 0x00443333 no class; they read an entity ID
// at 0x4 as 0x00443299 does, and the entity found is a ship. 0x00442c87 has no class either; it
// calls 0x00443333 on its own object, and only it uses the members past 0x4.
class fn_004432c7_Object
{
public:
	// HYPOTHESIS: an element of the vector: a system's index, a percentage to compare its health
	// with, and the direction.
	struct Data
	{
		int field_0x0;
		float field_0x4;
		bool field_0x8;
	};
	void fn_00442c87();
	tIndividualShipSystem *fn_00443270( int a );
	void fn_004432c7( float a );
	int fn_00443333( int a, bool b );

	char field_0x0[0x4];
	int field_0x4;
	int field_0x8;
	std::vector<void*> field_0xc;
};

#endif	// fn_004432c7_Object_h
