//	fn_005f6ab1_object.h: the tree whose constructor is 0x005f6ab1.

#ifndef fn_005f6ab1_object_h
#define fn_005f6ab1_object_h 1

// HYPOTHESIS: the library's tree constructor, as fn_005e9771_object (unsorted/fn_005E9000.cpp);
// 0x0055b48a is its initializer.
class fn_005f6ab1_object
{
public:
	fn_005f6ab1_object(const char& parg, char marg, const char& al);
	void fn_0055b48a();

	char	m_0;
	char	m_1;
	char	pad02[0xa];
	char	m_c;
};

#endif
