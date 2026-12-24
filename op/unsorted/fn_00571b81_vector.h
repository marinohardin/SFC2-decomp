#ifndef fn_00571b81_vector_h
#define fn_00571b81_vector_h 1

// HYPOTHESIS: a vector of pointers, named after its copy constructor (0x00571b81,
// unsorted/fn_00571000.cpp), which shows the four members.
struct fn_00571b81_vector {
	char alloc;
	long** first;
	long** last;
	long** limit;
	fn_00571b81_vector(const fn_00571b81_vector& x);
	int size() const
	{
		if (first == 0)
			return 0;
		return last - first;
	}
};

#endif	// fn_00571b81_vector_h
