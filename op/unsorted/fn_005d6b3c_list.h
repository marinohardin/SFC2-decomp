//	fn_005d6b3c_list.h: a list built with the node allocator 0x005d6b3c.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d6b3c_list_h
#define fn_005d6b3c_list_h 1

#include <list>

// The node allocator of the list below, in unsorted/fn_005D6000.cpp.
int* __stdcall fn_005d6b3c(int* a, int* b);

// HYPOTHESIS: the list of the captains' requests (0x0051c280). The exe has one destructor for every
// list of plain elements, claimed as std::list<int>'s (0x005d6a72), so this one has the library's
// constructor (the allocator copied, an empty head node, no elements) and hands on its destruction.
class fn_005d6b3c_list
{
public:
	fn_005d6b3c_list(const std::allocator<int>& a = std::allocator<int>())
		: m00(a), m04((int)(this->*fn_005d6b3c_member(fn_005d6b3c))(0, 0)), m08(0)
	{
	}
	// MATCH-ONLY: the original calls 0x005d6b3c as a member of the list (its this in ecx, not
	// read); it is claimed as a free function, so the call goes through a member pointer.
	typedef int* (fn_005d6b3c_list::*fn_005d6b3c_method)(int*, int*);
	static fn_005d6b3c_method fn_005d6b3c_member(int* (__stdcall *function)(int*, int*))
	{
		union
		{
			int* (__stdcall *function)(int*, int*);
			fn_005d6b3c_method member;
		} cast;
		cast.function = function;
		return cast.member;
	}
	~fn_005d6b3c_list() { typedef std::list<int> int_list; ((int_list*)this)->~int_list(); }
	std::allocator<int> m00;
	int m04;
	int m08;
};

#endif
