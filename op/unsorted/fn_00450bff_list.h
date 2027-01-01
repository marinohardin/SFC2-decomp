//	fn_00450bff_list.h: the library's list of ints, for the units built for speed that call its range erase
//	(0x00450bff).
// Evidence:  library (STL)

#ifndef fn_00450bff_list_h
#define fn_00450bff_list_h 1

#include <list>

// MATCH-ONLY: the class as an explicit specialization whose members are declared only. The game kept one
// copy of the range erase, built for size; the library's class would have these units emit a larger one
// under the same name, even where the member is declared as a specialization.
namespace std
{
template<> class list< int >
{
public:
	struct _Node;
	class iterator;
	~list();
	iterator end();
	iterator erase( iterator _F, iterator _L );	// 0x00450bff

protected:
	allocator< int > allocator;
	_Node* _Head;
	size_t _Size;
};

// Outside the class, so that tools/manifest.py does not read this iterator and another list's as one.
class list< int >::iterator
{
public:
	iterator() {}
	iterator( _Node* _P ) : _Ptr( _P ) {}

	_Node* _Ptr;
};

inline list< int >::iterator list< int >::end()
{
	return ( iterator( _Head ) );
}
}

#endif	// fn_00450bff_list_h
