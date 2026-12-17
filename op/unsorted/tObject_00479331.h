//	tObject_00479331.h: the container at +0x1b90 of fn_0090bed4_Object.
// Evidence:  fn_00522679.cpp's calls of 0x00479331 and fn_00479000.cpp's definition of it (original class unknown)

#ifndef tObject_00479331_h
#define tObject_00479331_h 1

// HYPOTHESIS: the value, node, iterator and insert result of a map<long,long>; the shape of
// 0x00479331 is the only evidence.
struct fn_00479331_value
{
	long first;
	long second;
	fn_00479331_value(const long& a, const long& b) : first(a), second(b) {}
};

struct fn_00479331_node
{
	char pad00[0xc];
	fn_00479331_value value;
};

struct fn_00479331_iterator
{
	fn_00479331_node* _Ptr;
	fn_00479331_value& operator*() const { return _Ptr->value; }
};

struct fn_00479331_result
{
	fn_00479331_iterator first;
	bool second;
};

// HYPOTHESIS: the container at +0x1b90 of fn_0090bed4_Object; the member returns a pointer
// to the slot for a key.
class tObject_00479331 {
public:
	int *fn_00479331(char *key);
	// HYPOTHESIS: the out-of-line tree insert 0x0057f946.
	fn_00479331_result fn_0057f946(const fn_00479331_value&);
};

#endif	// tObject_00479331_h
