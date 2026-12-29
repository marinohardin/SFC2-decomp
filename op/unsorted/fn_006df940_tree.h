//	fn_006df940_tree.h: a map from an address to its place in a list.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006df940_tree_h
#define fn_006df940_tree_h 1

#include <list>
#include "unsorted/fn_006cf290_object.h"

// HYPOTHESIS: the map from an address to its place in the list; 0x006df940 is its insert.
class fn_006df940_tree
{
public:
	struct value_type
	{
		value_type( const fn_006cf290_object& key, const std::list< fn_006cf290_object >::iterator& where ) :
			first( key ), second( where )
		{
		}

		fn_006cf290_object first;
		std::list< fn_006cf290_object >::iterator second;
	};
	struct node
	{
		node* _Left;
		node* _Parent;
		node* _Right;
		value_type _Value;
	};
	struct iterator
	{
		value_type* operator->() const { return &_Ptr->_Value; }

		node* _Ptr;
	};
	// HYPOTHESIS: the iterator as find returns it, through memory.
	struct place : public iterator
	{
		place( node* ptr ) { _Ptr = ptr; }
	};
	struct _Pairib
	{
		// MATCH-ONLY: forced, because 0x006df940 has it expanded where VC6 would call it.
		__forceinline _Pairib( const iterator& where, const bool& added ) : first( where ), second( added ) {}

		iterator first;
		bool second;
	};

	_Pairib fn_006df940( const value_type& value );
	// HYPOTHESIS: the library's find.
	place fn_006dfb90( const fn_006cf290_object& key );

	char	field_0[4];
	node*	_Head;
	char	field_8[0xc];
};

#endif
