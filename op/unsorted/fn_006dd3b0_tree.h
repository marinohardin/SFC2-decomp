//	fn_006dd3b0_tree.h: the tree with an unsigned key whose lower_bound is 0x006dd3b0.
// Evidence:  calls (original class unknown)

#ifndef fn_006dd3b0_tree_h
#define fn_006dd3b0_tree_h 1

#include <set>

// HYPOTHESIS: the library's lower_bound of a tree with an unsigned key; the key and value types are
// stand-ins.
struct fn_006dd3b0_less
{
	bool operator()(const unsigned int& _X, const unsigned int& _Y) const { return (_X < _Y); }
};
#ifdef FN_006DD3B0_TREE_DECLARED
// MATCH-ONLY: the tree with the one member declared, for a unit that calls it: VC6 expands the
// library's body even where the member is declared as a specialization.
namespace std
{
template<> class set<unsigned int, fn_006dd3b0_less>
{
public:
	struct _Kfn;
	typedef _Tree<unsigned int, unsigned int, _Kfn, fn_006dd3b0_less, allocator<unsigned int> > _Imp;
};
template<> class _Tree<unsigned int, unsigned int, set<unsigned int, fn_006dd3b0_less>::_Kfn, fn_006dd3b0_less, allocator<unsigned int> >
{
public:
	class iterator;
	iterator lower_bound( const unsigned int& _Kv );	// 0x006dd3b0
};
}
#endif
typedef std::set<unsigned int, fn_006dd3b0_less>::_Imp fn_006dd3b0_tree;
#ifdef FN_006DD3B0_TREE_DECLARED
class fn_006dd3b0_tree::iterator
{
public:
	iterator() {}
	iterator( const iterator& other ) : _Ptr( other._Ptr ) {}

	void* _Ptr;
};
#endif

#endif	// fn_006dd3b0_tree_h
