//	fn_0061b7f0_tree.h: the tree whose insert is STARFLEETOP 0x0061b7f0.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0061b7f0_tree_h
#define fn_0061b7f0_tree_h 1

#include <map>

// HYPOTHESIS: the original shares this insert among its maps of a number to a four-byte value (the
// session's maps at +0x80 and +0x11c, unsorted/fn_0060f950_Object.h); the value of the map it was
// compiled for is not known, hence the placeholder.
class fn_0061b7f0_Value;

#ifndef fn_0061b7f0_tree_LIBRARY	// MATCH-ONLY: the unit that defines the insert takes the library's classes
// MATCH-ONLY: whole classes with declared members only. With the library's own class in sight, VC6
// emits a copy of the insert even where a specialization of it is declared.
namespace std
{
template<> class map<long, fn_0061b7f0_Value *, less<long>, allocator<fn_0061b7f0_Value *> >
{
public:
	struct _Kfn;
};
template<> class _Tree<long, pair<const long, fn_0061b7f0_Value *>, map<long, fn_0061b7f0_Value *, less<long>, allocator<fn_0061b7f0_Value *> >::_Kfn, less<long>, allocator<fn_0061b7f0_Value *> >
{
public:
	typedef pair<const long, fn_0061b7f0_Value *>	value_type;
protected:
	struct _Node;
	typedef _Node*	_Nodeptr;
public:
	class iterator;
	friend class iterator;
	typedef pair<iterator, bool>	_Pairib;

	_Pairib	insert( const value_type& _V );
};
}
#endif

typedef std::_Tree<long, std::pair<const long, fn_0061b7f0_Value *>, std::map<long, fn_0061b7f0_Value *>::_Kfn,
	std::less<long>, std::allocator<fn_0061b7f0_Value *> > fn_0061b7f0_tree;

#ifndef fn_0061b7f0_tree_LIBRARY
class fn_0061b7f0_tree::iterator : public std::_Bidit<fn_0061b7f0_tree::value_type, ptrdiff_t>
{
protected:
	_Nodeptr	_Ptr;
};
#endif

#endif	// fn_0061b7f0_tree_h
