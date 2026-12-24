//	tObject_0042772f.h: the vector of four-byte values whose push_back is 0x0042772f, declared for
//	unsorted/fn_00427382.cpp and Meta/Servers/Ship/MetaSpecLoader.cpp.
#ifndef tObject_0042772f_h
#define tObject_0042772f_h 1

// HYPOTHESIS: the layout is that of the library's vector of four-byte values (allocator,
// first, last, end): 0x0042772f is its push_back and 0x00427883 its insert of a count of
// copies. They are written as members of this class.
class tObject_0042772f
{
public:
	void fn_0042772f( const int& aArg );
	void fn_00427883( int *aPos, unsigned int aCount, const int& aValue );
	unsigned int fn_size() const;
	char pad00[0x4];
	int *field_0x4;
	int *field_0x8;
	int *field_0xc;
};

#endif	// tObject_0042772f_h
