//	fn_006dbb20_vector.h: the vector of 16-bit values whose constructor is at 0x006dbb20, shared by
//	unsorted/fn_00685000.cpp, which calls it, and unsorted/fn_006DB000.cpp, which defines it.

#ifndef fn_006dbb20_vector_h
#define fn_006dbb20_vector_h 1

#include <memory>

// MATCH-ONLY: the library's class with its members declared only, so that VC6 calls them and emits
// no copy; the constructor's is the one name of the folded 0x006dbb20.
namespace std { template<class _Ty, class _A> class vector; }
namespace std { template<> class vector< unsigned short, allocator< unsigned short > >
{
public:
	explicit vector( const allocator< unsigned short >& al = allocator< unsigned short >() );
	vector( const vector& x );
	~vector();

protected:
	allocator< unsigned short >	m_allocator;
	unsigned short	*m_first;
	unsigned short	*m_last;
	unsigned short	*m_end;
};
}

#endif
