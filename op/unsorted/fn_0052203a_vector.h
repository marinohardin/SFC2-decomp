//	fn_0052203a_vector.h: the owner of 0x0052203a, a vector of eight-byte elements.
// Evidence:  accesses (original name and file unknown)

#ifndef fn_0052203a_vector_h
#define fn_0052203a_vector_h 1

// HYPOTHESIS: a vector of 8-byte elements; field_8 is the end pointer, the function removes one element.
struct fn_0052203a_vector {
	int field_0;
	int* field_4;
	int* field_8;
	void fn_0052203a(int* pos);
};

#endif // fn_0052203a_vector_h
