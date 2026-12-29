//	fn_006dfc10_vector.h: shared by fn_006DF000.cpp and fn_006DE000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006dfc10_vector_h
#define fn_006dfc10_vector_h 1

// HYPOTHESIS: a library vector of 0x14-byte elements; the element is not known.
class fn_006dfc10_elem
{
public:
	char	pad00[0x14];
};

class fn_006dfc10_vector
{
public:
	int fn_006dfc10();
	fn_006dfc10_elem* fn_006dfe50(const fn_006dfc10_elem* first, const fn_006dfc10_elem* last,
		fn_006dfc10_elem* dest);

	char				m_allocator;
	fn_006dfc10_elem*	m_first;
	fn_006dfc10_elem*	m_last;
	fn_006dfc10_elem*	m_end;
};

#endif
