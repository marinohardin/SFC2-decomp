#ifndef fn_00522441_vector_h
#define fn_00522441_vector_h 1

// HYPOTHESIS: copy constructor of a vector of 8-byte elements (allocator flag byte, first, last, end).
struct fn_00522441_elem
{
	int field_0;
	int field_4;
};

struct fn_00522441_vector
{
	char field_0;
	fn_00522441_elem* field_4;
	fn_00522441_elem* field_8;
	fn_00522441_elem* field_c;

	fn_00522441_vector(const fn_00522441_vector& other);
	// HYPOTHESIS: frees the elements; 0x005223dc's unwind state needs a destructor.
	~fn_00522441_vector() { operator delete(field_4); }

	// MATCH-ONLY: inlined helper; the original's name is unknown.
	int size() const
	{
		if (field_4 == 0) {
			return 0;
		}
		return field_8 - field_4;
	}
};

#endif
