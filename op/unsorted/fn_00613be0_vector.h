//	fn_00613be0_vector.h: the vector helpers for 0x10-byte elements at 0x00613be0 and 0x00613c30.

#ifndef fn_00613be0_vector_h
#define fn_00613be0_vector_h

// HYPOTHESIS: the 0x10-byte element of the vector helpers and the copy below; its type is not known.
struct fn_00613be0_entry
{
	long	m_pad[4];
};

// HYPOTHESIS: the library vector's _Ucopy and _Ufill for those elements.
struct fn_00613be0_vector
{
	fn_00613be0_entry*	fn_00613be0( const fn_00613be0_entry* first, const fn_00613be0_entry* last, fn_00613be0_entry* dest );
	void	fn_00613c30( fn_00613be0_entry* first, unsigned int n, const fn_00613be0_entry& value );
};

#endif // fn_00613be0_vector_h
