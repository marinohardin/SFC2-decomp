//	fn_0053f5ad_owner.h: the vector of bytes whose clear is 0x0053f461 and range erase 0x0053f5ad.
// Evidence:  its functions in unsorted/fn_0053F000.cpp (original name and file unknown)

#ifndef fn_0053f5ad_owner_h
#define fn_0053f5ad_owner_h 1

#include <xmemory>

// HYPOTHESIS: a vector-like class of bytes (first at 4, last at 8, end at 0xc); its layout
// (an allocator, then first, last, end) is VC6's std::vector<char>, and the two members
// below look like its clear (0x0053f461) and range erase (0x0053f5ad). The data store's buffer
// is cleared through it (tNotify.cpp). The names are placeholders.
class fn_0053f5ad_owner
{
public:
	void fn_0053f461();
	char *fn_0053f5ad( char *first, char *last );
	// MATCH-ONLY: the original read the last through an inlined accessor.
	char *end()
	{
		return m_08;
	}
	// MATCH-ONLY: the original inlined a destroy loop over the old tail; for bytes it
	// leaves only the dead store of the end into the argument slot.
	void fn_0053f5ad_destroy( char *first, char *last )
	{
		for ( ; first != last; ++first )
			m_00.destroy( first );
	}

	std::allocator<char> m_00;
	char *m_04;
	char *m_08;
	char *m_0c;
};

#endif	// fn_0053f5ad_owner_h
