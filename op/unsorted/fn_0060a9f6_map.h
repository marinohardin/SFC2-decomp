//	fn_0060a9f6_map.h: the two maps of 4-byte types at tPanelMgr+0x1b4, declared only.
// Evidence:  calls
//
// The index operator (0x0060a88f) and the insert (0x0060a9f6) claimed in
// unsorted/tPanelMgr__tClearOnNextClickScene.cpp.
// MATCH-ONLY: the two maps are declared here with that one member and no body, as the vectors in
// unsorted/tMapCtlrS_005B6F8A.cpp are. With the library's template VC6 expands the insert and emits the
// unit's own copies of both, even where a member specialization or an extern template is declared.
// Include it before anything that uses either map.

#ifndef fn_0060a9f6_map_h
#define fn_0060a9f6_map_h 1

#include <map>

template<> class std::map<unsigned long, int, std::less<unsigned long>, std::allocator<int> >
{
public:
	struct _Kfn;
	int& operator[]( const unsigned long& _Kv );
};
template<> class std::map<unsigned long, unsigned long, std::less<unsigned long>, std::allocator<unsigned long> >
{
public:
	typedef std::pair<const unsigned long, unsigned long> value_type;
	struct _Kfn
	{
		const unsigned long& operator()( const value_type& _X ) const { return ( _X.first ); }
	};
	typedef std::_Tree<unsigned long, value_type, _Kfn, std::less<unsigned long>, std::allocator<unsigned long> > _Imp;
	typedef std::pair<_Imp::iterator, bool> _Pairib;
	_Pairib insert( const value_type& _X );
};

#endif	// fn_0060a9f6_map_h
