//	fn_005fb3df_tree.h: the members that the tree of std::map<int, std::vector<std::string> > calls.
// Evidence:  calls (original file unknown)

#ifndef fn_005fb3df_tree_h
#define fn_005fb3df_tree_h 1

#include <map>
#include <string>
#include <vector>
#include "unsorted/fn_0046180d_Vector.h"
#include "unsorted/fn_00556ae8_tree.h"

// MATCH-ONLY: VC6 emits the map's insert in every unit that uses it, whatever is declared; the string
// vector's copy constructor and the tree's rotations it reaches are called by the names they are
// claimed under, so that the copies are the same.
template<> inline std::vector<std::string>::vector( const std::vector<std::string>& _X )
{
	( (fn_0046180d_Vector*)this )->fn_0046180d_Vector::fn_0046180d_Vector( (const fn_0046180d_Vector&)_X );
}
typedef std::map<int, std::vector<std::string> >::_Imp fn_005fb3df_tree;
template<> inline void fn_005fb3df_tree::_Lrotate( _Nodeptr _X )
{
	( (fn_00556ae8_tree*)this )->fn_00556fd0( (fn_00556ae8_tree::node*)_X );
}
template<> inline void fn_005fb3df_tree::_Rrotate( _Nodeptr _X )
{
	( (fn_00556ae8_tree*)this )->fn_00558526( (fn_00556ae8_tree::node*)_X );
}

// MATCH-ONLY: the library's _Construct for the node value of that map (0x005fb06b), written out as a
// specialization, as for 0x005fba9d.
// HYPOTHESIS: the pair is std::map<int, std::vector<std::string> >'s value; 0x0046180d is the vector's
// copy constructor.
namespace std
{
// FUNCTION: STARFLEETOP 0x005fbaca
template<> inline void _Construct( std::pair<const int, std::vector<std::string> > *_P, const std::pair<const int, std::vector<std::string> >& _V )
{
	new ((void *)_P) std::pair<const int, std::vector<std::string> >( _V );
}
}

#endif	// fn_005fb3df_tree_h
