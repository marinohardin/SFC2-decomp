//	fn_0045d908_Object.h: the object 0x0045d908 is called on.
// Evidence:  none for the class; 0x0045d908 is called on this by tState_Campaign's slot 1
//            (0x0045d963), and writes +0x1128 and +0x112c.
// unsorted/fn_0045D908.cpp still declares its own copy; it should include this header instead.

#ifndef fn_0045d908_Object_h
#define fn_0045d908_Object_h 1

// HYPOTHESIS: the symbol table gives this member function no class; only the members used here
// are declared, and their types are read from the accesses. Its caller passes a tState_Campaign,
// whose layout (unsorted/tCampaignState.h) places +0x1128 and +0x112c inside the queue at +0x1114;
// which of the two is right is not settled, so the function keeps this class.
class fn_0045d908_Object {
public:
	void fn_0045d908();

	char m00[0x1128];
	int m1128;
	int m112c;
};

// HYPOTHESIS: 0x1130, the end of the last member the function writes.
typedef char fn_0045d908_Object_size_is_0x1130[sizeof(fn_0045d908_Object) == 0x1130 ? 1 : -1];

#endif	// fn_0045d908_Object_h
