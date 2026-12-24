//	fn_005de28c_Vector.h: moved from unsorted/fn_005DE000.cpp so that another unit can use it.

#ifndef fn_005de28c_Vector_h
#define fn_005de28c_Vector_h 1

class tNewsStory;

// HYPOTHESIS: a library vector of pointers (allocator byte, then first, last, end); the element
// type is taken as the news stories the predicates in unsorted/fn_005DE000.cpp order. The game's
// std::vector insert is defined in the class and so cannot be claimed there; the class is declared
// by hand.
class fn_005de28c_Vector
{
public:
	void fn_005de28c(tNewsStory** p, tNewsStory* const* f, tNewsStory* const* l);
	unsigned int size() const;
	void _Destroy(tNewsStory** f, tNewsStory** l);
	tNewsStory** _Ucopy(tNewsStory* const* f, tNewsStory* const* l, tNewsStory** p);
	void _Ufill(tNewsStory** f, unsigned int n, tNewsStory* const& x);

	char m00_allocator[0x4];
	tNewsStory** m04_first;
	tNewsStory** m08_last;
	tNewsStory** m0c_end;
};

#endif // fn_005de28c_Vector_h
