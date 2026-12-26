//	fn_005d6a66_value.h: a counted pointer in a tree node, released by 0x005d6a66.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6a66_value_h
#define fn_005d6a66_value_h 1

class fn_0046de63_Object;

// HYPOTHESIS: the value a node of fn_005d92b9_object holds at +0x0c; 0x005d6a66 destroys it
// in place.
class fn_005d6a66_value
{
public:
	void fn_005d6a66();

	fn_0046de63_Object* m_00;
};

#endif
