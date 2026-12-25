#if !defined( fn_0050cc11_type_h )
#define fn_0050cc11_type_h

#include <list>

#include "unsorted/fn_0050de56_element.h"

struct fn_0050cc11_entry;

// HYPOTHESIS: a name of 16 bytes (0x0050cec5): the list's node allocation (0x0042d9c8) asks for 0x18.
struct fn_0050cc11_name
{
	int	field_0[4];
};

// MATCH-ONLY: the node allocation is a specialization in fn_0042D5FF.cpp.
template<> std::list<long>::_Nodeptr std::list<long>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg );

// MATCH-ONLY: reaches the protected node allocation by the name its callers use.
struct fn_0050cc11_name_access : public std::list<long>
{
	void *buynode( void *_Narg, void *_Parg ) { return _Buynode( (_Nodeptr)_Narg, (_Nodeptr)_Parg ); }
};

typedef std::list<int> fn_0050cc11_shared_list;

// MATCH-ONLY: the two bodies the linker shares with other lists, called by the names they have.
template<> inline std::list<fn_0050cc11_name>::_Nodeptr std::list<fn_0050cc11_name>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	return (_Nodeptr)( (fn_0050cc11_name_access*)this )->buynode( _Narg, _Parg );
}
template<> inline std::list<fn_0050cc11_name>::~list()
{
	( (fn_0050cc11_shared_list*)this )->~fn_0050cc11_shared_list();
}

// HYPOTHESIS: four lists, two positions in the last, a number and a name. The first two lists
// allocate nodes of 0x2c bytes; the third holds pointers the destructor deletes. It is probably
// fn_0050cec5_Owner (fn_0050CAB5.cpp), which inserts in a list at the same +0x24.
class fn_0050cc11_type
{
public:
	fn_0050cc11_type( unsigned short param_1, const char *param_2 );
	~fn_0050cc11_type();

	// HYPOTHESIS: records a link from param_6 to param_7; the class and the parameters from the
	// call in 0x0050cef5.
	void fn_0050d0fa( unsigned short param_1, const char *param_2, const char *param_3, long param_4, fn_0050cc11_type *param_5, fn_0050cc11_type *param_6, fn_0050cc11_type *param_7 );
	// HYPOTHESIS: members by the calls in 0x0050dbd4. The first answers the object to play on the
	// way to number param_1 and sets *param_3 to a name; the others answer a name to play, or 0.
	fn_0050cc11_type *fn_0050d709( unsigned short param_1, const char *param_2, const char **param_3, long param_4 );
	const char *fn_0050ddad( char *param_1, char param_2 );
	const char *fn_0050ddf2( char *param_1 );
	const char *fn_0050de25();

	std::list<fn_0050de56_element>	field_0;
	std::list<fn_0050de56_element>	field_c;
	std::list<fn_0050cc11_entry*>	field_18;
	std::list<fn_0050cc11_name>					field_24;
	std::list<fn_0050cc11_name>::iterator		field_30;
	std::list<fn_0050cc11_name>::iterator		field_34;
	unsigned short					field_38;
	char							field_3a[32];
};

typedef char fn_0050cc11_type_size_is_0x5c[ sizeof( fn_0050cc11_type ) == 0x5c ? 1 : -1 ];

#endif
