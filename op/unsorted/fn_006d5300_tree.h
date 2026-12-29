//	fn_006d5300_tree.h: the map unsorted/fn_006D5000.cpp keeps its objects in; its insert stands in
//	unsorted/fn_006DC000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d5300_tree_h
#define fn_006d5300_tree_h 1

#include "unsorted/fn_006dc870_tree.h"

struct fn_006d5300_key;
class fn_006d5300_entry;
class fn_006d5300_value;

// MATCH-ONLY: the map's insert and find, by the copies the original calls.
class fn_006d5300_tree : public fn_006dc870_tree
{
public:
	_Pairib fn_006dc790( const fn_006d5300_value& _V );
	iterator fn_006dfb90( const fn_006d5300_key& _Kv );
	fn_006d5300_entry& operator[]( const fn_006d5300_key& _Kv );
};

#endif	// fn_006d5300_tree_h
