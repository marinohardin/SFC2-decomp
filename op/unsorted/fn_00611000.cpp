// Unit:      unsorted/fn_00611000.cpp
// Functions: 0x006111e0 to 0x00611f90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// MATCH-ONLY: these members of basic_string are called, never emitted here.
#define XSTRING_OUT_OF_LINE_ERASE
#define XSTRING_OUT_OF_LINE_FREEZE
#define XSTRING_OUT_OF_LINE_GROW
#include <string.h>
#include <map>
#include <vector>

#include "unsorted/fn_00619af0_owner.h"
#include "unsorted/fn_00614330_Owner.h"
#include "unsorted/fn_00614460_Error.h"
#include "unsorted/fn_00616000_DirectPlayHolder.h"
#include "unsorted/Integer.h"
#include "Common/DataStore/Streamable.h"

// MATCH-ONLY: map's insert (0x00612c20) by the name the symbol table has for the folded function, for
// 0x00611c30: a specialization with that member only, so that this unit emits no copy of the
// library's functions. It comes before Database.h, which has a member of this type.
namespace nDatabase { class tDatabaseObject; }
typedef std::vector< nDatabase::tDatabaseObject* > fn_00611c30_value;
namespace std
{
template<> class map< long, fn_00611c30_value >
{
public:
	typedef pair< const long, fn_00611c30_value > value_type;
	struct _Kfn :
		public unary_function< value_type, long > {
		const long& operator()( const value_type& _X ) const { return _X.first; }
	};
	typedef _Tree< long, value_type, _Kfn, less< long >, allocator< fn_00611c30_value > > _Imp;
	typedef _Imp::iterator iterator;

	pair< iterator, bool > insert( const value_type& _X );

private:
	_Imp	_Tr;
};
}
typedef std::map< long, fn_00611c30_value > fn_00611c30_index;

#include "Common/Database/Database.h"
#define fn_00612a20_class_CONSTRUCTOR	// MATCH-ONLY: for 0x006111e0
#define fn_00432c88_Object_INLINE_TWIN	// MATCH-ONLY: for 0x006111e0
#include "unsorted/fn_00612a20_class.h"
#include "unsorted/fn_0060f950_Object.h"
#include "unsorted/fn_00610860_Object.h"
#include "unsorted/fn_006182b0_owner.h"
#include "unsorted/tActionBase.h"
#include "unsorted/fn_00617da0_owner.h"

char* fn_004307c5();
void fn_006123b0( const char* pText );
char **fn_006d4050(char **node);

// MATCH-ONLY: the folded copy (0x00687860), under the name the symbol table has for it.
namespace std
{
nDatabase::tDatabase::tLockInfo** copy( nDatabase::tDatabase::tLockInfo** _F,
	nDatabase::tDatabase::tLockInfo** _L, nDatabase::tDatabase::tLockInfo** _X );
}

// MATCH-ONLY: the library's clear of a vector of pointers, with the copy and the empty _Destroy
// (0x006dfe40) by the names the symbol table has for the folded functions.
class fn_006111e0_vector : public std::vector<unsigned short>
{
public:
	typedef nDatabase::tDatabase::tLockInfo	**copy_iterator;

	iterator	eraseRange( iterator first, iterator last )
	{
		iterator s = (iterator)std::copy( (copy_iterator)last, (copy_iterator)end(), (copy_iterator)first );
		_Destroy( s, end() );
		_Last = s;
		return first;
	}
	void	clearAll() { eraseRange( begin(), end() ); }
};

// HYPOTHESIS: the map at +0x80 holds a record for each player, by its id.
typedef std::map<long, fn_006141b0_class*>::_Imp fn_006111e0_imp;
class fn_006111e0_tree : public fn_006111e0_imp
{
public:
	// MATCH-ONLY: the library's _Inc (<xtree>), which 0x006111e0 expands, with the shared _Min by
	// its claimed name; VC6 leaves a call to a specialization of _Inc itself.
	class walker : public fn_006111e0_imp::iterator
	{
	public:
		walker( const fn_006111e0_imp::iterator& other ) : fn_006111e0_imp::iterator( other ) {}
		__forceinline void	next()
		{
			if ( !_Isnil( _Right( _Ptr ) ) )
				_Ptr = (_Nodeptr)fn_006d4050( (char **)_Right( _Ptr ) );
			else
			{
				_Nodeptr _P;
				while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
					_Ptr = _P;
				if ( _Right( _Ptr ) != _P )
					_Ptr = _P;
			}
		}
	};
	friend class walker;
};

// The insert the original calls for the map at +0x11c (0x0061b7f0).
#include "unsorted/fn_0061b7f0_tree.h"

// Empty lines keep the line numbers.

// MATCH-ONLY: map's operator[], written on that insert.
class fn_006111e0_map : public std::map<long, long>::_Imp
{
public:
	fn_0061b7f0_tree::_Pairib	insertValue( const value_type& value )
	{
		return ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
	}
	long&	operator[]( const long& key )
	{
		return ( **(iterator *)&insertValue( value_type( key, long() ) ).first ).second;
	}
};

#include "unsorted/fn_006111e0_key.h"








// The record's constructor is in the header above; empty lines keep the line numbers.








// HYPOTHESIS: the type of the second handler; its text comes from slot 1, as exception's what().
// Lists the players of a session: DirectPlay's callback fills the map at +0x80, and each of its
// records becomes an entry of the list.
// FUNCTION: STARFLEETOP 0x006111e0
long fn_0060f950_Object::fn_006111e0( std::vector< c_0043127f_src* >* list, GUID* guid, int c )
{
	long hr = 0;
	try
	{
		if ( guid == 0 )
			hr = fn_00615140( g_007bb028, 0, 0 );
		else
			hr = fn_00615140( *guid, 0x80, 0 );
		( (fn_006111e0_vector *)list )->clearAll();
		if ( hr >= 0 )
		{
			fn_006111e0_tree* players = (fn_006111e0_tree *)&field_80;
			for ( fn_006111e0_tree::walker it = players->begin(); it != players->end(); it.next() )
			{
				fn_006141b0_class* record = ( *it ).second;
				fn_00612a20_class* player = new fn_00612a20_class( (unsigned long)record->m00, record->m04, record->m28,
					record->m34, record->m38, record->m20, record->m24, field_08,
					( *(fn_006111e0_map *)&field_11c )[ (const fn_006111e0_key &)record->m00 ], record->m1c, record->m3c );
				fn_00617fb0( list, (c_0043127f_src *)player );
			}
		}
		else
			throw fn_00614460_Error( hr, "EnumPlayers failed", fn_00619a20_Context() );
	}
	catch ( fn_00614460_Error& e )
	{
		fn_006123b0( e.v1() );
	}
	catch ( exception& e )
	{
		fn_006123b0( e.what() );
	}
	return fn_00617960( hr );
}

// HYPOTHESIS: an error class with vtable 0x007b6600 and no name in the exe. Its bases are a class
// with vtable 0x007b660c, whose 0x10 bytes after exception are fn_00619af0_owner's context, and a
// long at +0x1c.
class fn_00611530_base : public fn_00619af0_owner
{
public:
	fn_00611530_base( const fn_00611530_base& other )
		: fn_00619af0_owner( other )
	{
	}


};

// MATCH-ONLY: the long sits in a class of its own with an implicit copy constructor, so that it is
// copied before the derived vtable is stored.
class fn_00611530_result : public fn_00611530_base
{
public:
	long	m1c;
};

class fn_00611530_owner : public fn_00611530_result
{
public:
	fn_00611530_owner( const fn_00611530_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00611530
fn_00611530_owner::fn_00611530_owner( const fn_00611530_owner& other )
	: fn_00611530_result( other )
{
}

// HYPOTHESIS: an error class with vtable 0x007b660c and no name in the exe, derived as 0x006107f0's.
class fn_00611560_owner : public fn_00619af0_owner
{
public:
	fn_00611560_owner( const fn_00611560_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00611560
fn_00611560_owner::fn_00611560_owner( const fn_00611560_owner& other )
	: fn_00619af0_owner( other )
{
}

// HYPOTHESIS: an error class with vtable 0x007b6618 and no name in the exe, derived as 0x006107f0's.
class fn_00611580_owner : public fn_00619af0_owner
{
public:
	fn_00611580_owner( const fn_00611580_owner& other );
};

// HYPOTHESIS: the compiler's implicit copy constructor, written out.
// FUNCTION: STARFLEETOP 0x00611580
fn_00611580_owner::fn_00611580_owner( const fn_00611580_owner& other )
	: fn_00619af0_owner( other )
{
}

// FUNCTION: STARFLEETOP 0x006115d0
int fn_0060f950_Object::fn_006115d0()
{
	return field_d8.m20;
}

// FUNCTION: STARFLEETOP 0x006115e0
bool fn_0060f950_Object::fn_006115e0()
{
	return field_d8.m24;
}

// FUNCTION: STARFLEETOP 0x006115f0
int fn_0060f950_Object::fn_006115f0( fn_0060f640_str* name, fn_0060f640_str* b )
{
	return fn_00615520( name, b, false, 0x200 );
}

// FUNCTION: STARFLEETOP 0x00611610
long fn_0060f950_Object::fn_00611610( long number )
{
	long player = ( (fn_00617da0_owner*)this )->fn_00618480( number );
	if ( player == 0 )
		return 0x83e;
	fn_00615a00( player );
	return 0;
}

// FUNCTION: STARFLEETOP 0x00611640
long fn_0060f950_Object::fn_00611640( long number, fn_0060f640_str* name )
{
	long player = ( (fn_00617da0_owner*)this )->fn_00618480( number );
	if ( player == 0 )
		return 0x83e;
	fn_00615d00( player, name );
	return 0;
}

// HYPOTHESIS: the string class's comparison with a C string, expanded wherever it is used, as in
// 0x006104d0.
inline bool fn_00611670_equal( const fn_0060f640_str& a, const char* b )
{
	fn_0060f640_str other( b );
	return a.fn_0060f6f0( other );
}

// FUNCTION: STARFLEETOP 0x00611670
int fn_0060f950_Object::fn_00611670( GUID* guid, fn_0060f640_str* name )
{
	std::vector< c_0043127f_src* > list;
	if ( guid == 0 )
		fn_vtbl_38( &list, (int)&field_08, 1 );
	else
		fn_vtbl_38( &list, (int)guid, 1 );
	for ( std::vector< c_0043127f_src* >::iterator it = list.begin(); it != list.end(); ++it )
	{
		fn_00612a20_class* player = (fn_00612a20_class *)*it;
		if ( fn_00611670_equal( *name, player->m10.fn_0060f6d0() ) )
			return player->m1c;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00611750
long fn_0060f950_Object::fn_00611750( int unused )
{
	field_d8.m24 = true;
	return ( (fn_00616000_DirectPlayHolder*)this )->fn_00616e30( field_d8.m00, (fn_00616d30_Data*)&field_d8.m20 );
}

extern "C" __declspec(dllimport) long __stdcall CoInitialize( void* reserved );
#include "unsorted/g_00c3b468_Owner.h"

// Starts COM and reads the network settings; on a failure it closes DirectPlay and returns 30.
// HYPOTHESIS: the caught type is a guess from the call through slot 1.

// FUNCTION: STARFLEETOP 0x00611770
int fn_0060f950_Object::fn_00611770()
{
	try
	{
		if ( CoInitialize( 0 ) < 0 )
			throw fn_00619b50_Error( "CoInitialize failed", fn_00619a20_Context() );
		field_138 = fn_006183a0( "Network", "MulticastServer" );
		if ( fn_006183a0( "Network", "NetDbgFile" ) )
			g_00c3b468_Owner::g_00c3b468.fn_0060f810( "dpnetdbg.txt" );
		else
			g_00c3b468_Owner::g_00c3b468.fn_0060f810( "" );
		return 0;
	}
	catch ( exception& e )
	{
		fn_006123b0( e.what() );
		( (fn_00616000_DirectPlayHolder*)this )->fn_006169a0();
		return 30;
	}
	catch ( ... )
	{
		fn_006123b0( "Unhandled Exception!!!" );
		( (fn_00616000_DirectPlayHolder*)this )->fn_006169a0();
		throw;
	}
}

// HYPOTHESIS: its class is not known; this is passed on to both callees.
class fn_00611880_owner
{
public:
	long fn_00611880();
};

// FUNCTION: STARFLEETOP 0x00611880
long fn_00611880_owner::fn_00611880()
{
	((fn_006182b0_owner*)this)->fn_00618320();
	((fn_00616000_DirectPlayHolder*)this)->fn_006169a0();
	return 0;
}

// FUNCTION: STARFLEETOP 0x006118a0
int fn_0060f950_Object::fn_006118a0( int time )
{
	unsigned long end = g_00c3b62c->fn_00614330() + time;
	do
	{
		if ( field_130 && field_134 < 100 )
		{
			static unsigned long last = g_00c3b62c->fn_00614330();
			if ( (unsigned long)g_00c3b62c->fn_00614330() > last + 100 )
			{
				field_134++;
				g_00c3b62c->fn_006143c0( field_d8.m00, 0, 1 );
				last = g_00c3b62c->fn_00614330();
			}
		}
		if ( field_44 )
			fn_00617eb0();
	}
	while ( (unsigned long)g_00c3b62c->fn_00614330() < end );
	return 0;
}

// FUNCTION: STARFLEETOP 0x00611960
long fn_0060f950_Object::fn_00611960()
{
	g_00c3b62c->fn_006143c0( field_d8.m00, 0, 10 );
	return 0;
}

// FUNCTION: STARFLEETOP 0x00611980
int tActionBase::vfunction2( void *sender, long code )
{
	return 0;
}

// FUNCTION: STARFLEETOP 0x00611990
long fn_0060f950_Object::fn_00611990( fn_0060f640_str* a, fn_0060f640_str* b )
{
	// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
	*(CryptoPP::Integer*)&field_c0 = *(const CryptoPP::Integer*)a;
	*(CryptoPP::Integer*)&field_cc = *(const CryptoPP::Integer*)b;
	return 0;
}

#include "unsorted/fn_00613240_tree.h"
#include "unsorted/fn_00672780_tree.h"

// HYPOTHESIS: the map at +0x80 again, whose key is a player's id.
// MATCH-ONLY: the library's find, once with the lower bound 0x00613240 and once with the one whose
// node 0x00672780 finds.
class fn_006119c0_map : public fn_00613240_tree
{
public:
	__forceinline iterator	lower( const unsigned long& key )
	{
		return iterator( (_Nodeptr)( (fn_00672780_tree *)this )->fn_00672780( key ) );
	}
	__forceinline iterator	findFirst( const unsigned long& key )
	{
		iterator _P = fn_00613240( key );
		return ( _P == end() || key < ( (fn_00672780_node *)_P._Mynode() )->m0c ? end() : _P );
	}
	__forceinline iterator	findSecond( const unsigned long& key )
	{
		iterator _P = lower( key );
		return ( _P == end() || key < ( (fn_00672780_node *)_P._Mynode() )->m0c ? end() : _P );
	}
};

// FUNCTION: STARFLEETOP 0x006119c0
long fn_0060f950_Object::fn_006119c0( int a, int b, long* to, long* from, void* data, unsigned long capacity, unsigned long* size )
{
	*to = 0;
	*from = 0;
	unsigned long receiver = 0;
	unsigned long sender = 0;
	( (fn_00616000_DirectPlayHolder *)this )->fn_00616470( (long *)&sender, (long *)&receiver, data, size, 1 );
	if ( *size == 0 )
		return 0;
	if ( receiver != 0 )
	{
		fn_006119c0_map::iterator it = ( (fn_006119c0_map *)&field_80 )->findFirst( receiver );
		if ( it != ( (fn_006119c0_map *)&field_80 )->end() )
			*to = ( (fn_006141b0_class *)( *it ).second )->m20;
		else
			return 0x835;
	}
	if ( sender != 0 )
	{
		fn_006119c0_map::iterator it = ( (fn_006119c0_map *)&field_80 )->findSecond( sender );
		if ( it != ( (fn_006119c0_map *)&field_80 )->end() )
			*from = ( (fn_006141b0_class *)( *it ).second )->m20;
		else
			return 0x835;
	}
	if ( capacity < *size )
		return 0x401;
	return 0;
}

// HYPOTHESIS: the id of the group of all players, 0 when there is none.
inline int fn_00611af0_id( const fn_00614270_owner& group )
{
	return (unsigned int)group.field_00 > 0 ? group.field_00 : 0;
}

// HYPOTHESIS: 0x00616330 is claimed on fn_00616000_DirectPlayHolder, which has this class's layout;
// the two are to be merged.
// FUNCTION: STARFLEETOP 0x00611af0
long fn_0060f950_Object::fn_00611af0( int to, int from, const void* data, unsigned long size, int e, int kind, int g )
{
	if ( field_40 == 5 )
	{
		fn_00617e60( data, size );
		return 0;
	}
	long hr = 0;
	if ( e == 0 )
	{
		int player;
		if ( to != 0 )
		{
			if ( to != -1 )
			{
				player = fn_00618480( to );
				if ( player == 0 )
					return 0x834;
			}
			else
				player = !field_138 ? 0 : fn_00611af0_id( field_18 );
		}
		else
		{
			fn_00617e60( data, size );
			player = !field_138 ? 0 : fn_00611af0_id( field_18 );
		}
		int flags = 0x600;
		switch ( kind )
		{
		case 1:
		case 2:
			flags = 0x601;
			break;
		case 3:
			flags = 0x640;
			break;
		case 4:
			flags = 0x620;
			break;
		}
		if ( from != field_d8.m20 )
			return 0x834;
		if ( player == field_d8.m00 )
		{
			fn_00617e60( data, size );
			return 0;
		}
		hr = ( (fn_00616000_DirectPlayHolder *)this )->fn_00616330( field_d8.m00, player, flags, data, size, 0, 1000, 0, 0 );
	}
	return fn_00617960( hr );
}

// FUNCTION: STARFLEETOP 0x00611c20
long fn_0060f950_Object::fn_00611c20( int value )
{
	field_bc = value;
	return 0;
}

#include "unsorted/fn_00612b50_vector.h"
#include "unsorted/fn_00612b90_Owner.h"
#include "unsorted/fn_00612bb0_vector.h"
#include "unsorted/fn_00612be0_vector.h"
#include "unsorted/fn_006132c0_vector.h"
#include "unsorted/fn_00618830_owner.h"
#include "unsorted/fn_00619190_owner.h"
#include "unsorted/tMapTerrain_vector.h"

CryptoPP::Integer* fn_00613cc0( CryptoPP::Integer* first, CryptoPP::Integer* last, CryptoPP::Integer* dest );

// MATCH-ONLY: map's operator[] for the map at +0x5c, written on the insert the original calls here
// (0x00612c20), which is declared at the top of the file.
class fn_00611c30_map : public std::map<long, long>
{
public:
	long&	insertValue( const value_type& value )
	{
		iterator it = *(iterator *)&( (fn_00611c30_index *)this )->insert( *(const fn_00611c30_index::value_type *)&value ).first;
		return ( *it ).second;
	}
	long&	operator[]( const long& key ) { return insertValue( value_type( key, long() ) ); }
};

// HYPOTHESIS: a serial port's name and a flag.
struct fn_00611c30_port
{
	fn_0060f640_str	m00;
	bool			m0c;
};

// MATCH-ONLY: the port's deleting destructor, by its address.
struct fn_00613ed0_port
{
	void	fn_00613ed0( unsigned int flags );
};

// MATCH-ONLY: the library's vector of the ports, as far as 0x00611c30 expands it.
class fn_00611c30_ports
{
public:
	typedef fn_00611c30_port	*iterator;
	typedef const fn_00611c30_port	*const_iterator;

	fn_00611c30_ports( const fn_00611c30_ports& other )
		: allocator( other.allocator )
	{
		_First = allocator.allocate( other.size(), (void *)0 );
		_Last = (iterator)( (fn_00612b50_vector *)this )->fn_00612b50( (fn_00612b50_vector::entry *)other.begin(),
			(fn_00612b50_vector::entry *)other.end(), (fn_00612b50_vector::entry *)_First );
		_End = _Last;
	}
	~fn_00611c30_ports()
	{
		destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
	}
	iterator	begin() { return _First; }
	iterator	end() { return _Last; }
	const_iterator	begin() const { return _First; }
	const_iterator	end() const { return _Last; }
	unsigned int	size() const { return _First == 0 ? 0 : _Last - _First; }

private:
	void	destroy( iterator first, iterator last )
	{
		for ( ; first != last; ++first )
			( (fn_00613ed0_port *)first )->fn_00613ed0( 0 );
	}

	std::allocator<fn_00611c30_port>	allocator;
	iterator	_First, _Last, _End;
};

// MATCH-ONLY: the library's assignment of a vector of the names, with the functions it calls by the
// names they are claimed with.
class fn_00611c30_names
{
public:
	typedef fn_0060f640_str	*iterator;
	typedef const fn_0060f640_str	*const_iterator;
	typedef fn_00612be0_vector::entry	entry;

	const_iterator	begin() const { return _First; }
	const_iterator	end() const { return _Last; }
	unsigned int	size() const { return ( (const std::vector< tMapTerrain > *)this )->size(); }
	unsigned int	capacity() const { return ( (fn_00612b90_Owner *)this )->fn_00612b90(); }
	unsigned int	count() const { return _First == 0 ? 0 : _Last - _First; }
	__forceinline fn_00611c30_names&	operator=( const fn_00611c30_names& _X )
	{
		if ( this == &_X )
			;
		else if ( _X.count() <= size() )
		{
			iterator _S = copy( _X.begin(), _X.end(), _First );
			destroy( _S, _Last );
			_Last = _First + _X.size();
		}
		else
		{
			unsigned int _N = _X.size();
			if ( _N <= capacity() )
			{
				const_iterator _S = _X.begin() + size();
				copy( _X.begin(), _S, _First );
				ucopy( _S, _X.end(), _Last );
				_Last = _First + _X.size();
			}
			else
			{
				destroy( _First, _Last );
				allocator.deallocate( _First, _End - _First );
				_First = allocator.allocate( _X.size(), (void *)0 );
				_Last = ucopy( _X.begin(), _X.end(), _First );
				_End = _Last;
			}
		}
		return *this;
	}

private:
	static iterator	copy( const_iterator _F, const_iterator _L, iterator _P )
	{
		return (iterator)fn_00613cc0( (CryptoPP::Integer *)_F, (CryptoPP::Integer *)_L, (CryptoPP::Integer *)_P );
	}
	iterator	ucopy( const_iterator _F, const_iterator _L, iterator _P )
	{
		return (iterator)( (fn_00612be0_vector *)this )->fn_00612be0( (entry *)_F, (entry *)_L, (entry *)_P );
	}
	void	destroy( iterator _F, iterator _L ) { ( (fn_00612bb0_vector *)this )->fn_00612bb0( _F, _L ); }

	std::allocator<fn_0060f640_str>	allocator;
	iterator	_First, _Last, _End;
};

// FUNCTION: STARFLEETOP 0x00611c30
long fn_0060f950_Object::fn_00611c30( std::vector< c_004329af_entry >* list, int unused )
{
	switch ( field_40 )
	{
	case 4:
	{
		fn_00618830_owner* connection = (fn_00618830_owner *)( *(fn_00611c30_map *)&field_5c )[ 4 ];
		fn_00611c30_ports ports( *(fn_00611c30_ports *)connection->m_1c->fn_00619190() );
		for ( fn_00611c30_ports::iterator it = ports.begin(); it != ports.end(); ++it )
		{
			fn_00611c30_port port( *it );
			( (fn_006132c0_vector *)list )->fn_006132c0( (fn_0060f640_str *)list->end(), 1, port.m00 );
		}
		break;
	}
	case 3:
		*(fn_00611c30_names *)list = *(const fn_00611c30_names *)&field_4c;
		break;
	}
	return 0;
}

// HYPOTHESIS: the two results are DirectPlay's "connecting" and "no connection".
// FUNCTION: STARFLEETOP 0x00611eb0
long fn_0060f950_Object::fn_00611eb0()
{
	std::vector< void* > list;
	long hr = fn_006149b0( &list, 0x51, fn_004307c5(), "", 0 );
	if ( field_bc )
	{
		if ( hr == 0 )
		{
			fn_006149b0( &list, 0x51, fn_004307c5(), "", 0 );
			( (fn_00610860_Object *)field_bc )->v3( 0x1450 );
		}
		else if ( hr == 0x8877015e )
			( (fn_00610860_Object *)field_bc )->v3( 0x14b9 );
		else if ( hr == 0x887700aa )
			( (fn_00610860_Object *)field_bc )->v3( 0x1451 );
		else
			( (fn_00610860_Object *)field_bc )->v3( 0x1451 );
	}
	return hr;
}

#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_00612b10_vector.h"
#include "unsorted/fn_00612b50_vector.h"
#include "unsorted/fn_00614510_owner.h"
#include "unsorted/fn_00618830_owner.h"
#include "unsorted/fn_00619190_owner.h"

extern bool g_00c3b630;	// HYPOTHESIS: set once the sessions were looked for over a modem
#include "unsorted/g_00c3b638_Owner.h"	// the empty string
void fn_00613d90( fn_00612b50_vector::entry* dest, fn_00612b50_vector::entry* src );

// HYPOTHESIS: the string class's other comparison with a C string, expanded as fn_00611670_equal is.
inline bool fn_00611f90_differs( const fn_0060f640_str& a, const char* b )
{
	fn_0060f640_str other( b );
	return a.fn_0060f770( other );
}

// MATCH-ONLY: the insert the original calls for the map at +0x5c (0x006135a0).
typedef std::map<long, long>::_Imp fn_00611f90_tree;
template<> fn_00611f90_tree::_Pairib fn_00611f90_tree::insert( const value_type& _V );

// MATCH-ONLY: map's operator[] and insert, with the pair's constructor by its shared name.
class fn_00611f90_map : public std::map<long, long>
{
public:
	__forceinline fn_006724f0_pair	insertValue( const value_type& value )
	{
		fn_00611f90_tree::_Pairib result = _Tr.insert( value );
		return fn_006724f0_pair( *(fn_006dc5c0_tree::iterator *)&result.first, result.second );
	}
	__forceinline long&	operator[]( const long& key )
	{
		fn_006dc5c0_tree::iterator it = insertValue( value_type( key, long() ) ).first;
		return ( **(iterator *)&it ).second;
	}
};

// HYPOTHESIS: a serial port's name and a flag.
struct fn_00611f90_port
{
	fn_00611f90_port() : m00( 0 ), m0c( false ) {}
	fn_00611f90_port&	operator=( const fn_00611f90_port& other )
	{
		// MATCH-ONLY: the string's assignment is claimed as CryptoPP::Integer's (0x0060f790).
		*(CryptoPP::Integer*)&m00 = *(const CryptoPP::Integer*)&other.m00;
		m0c = other.m0c;
		return *this;
	}

	fn_0060f640_str	m00;
	bool			m0c;
};

// MATCH-ONLY: the library's copy and destruction of a vector's elements, by the names of the
// functions it calls; __forceinline because VC6 leaves the plain form a call.
inline fn_0060f640_str* fn_00611f90_copy( void* self, const fn_0060f640_str* first, const fn_0060f640_str* last, fn_0060f640_str* dest )
{
	return (fn_0060f640_str *)( (fn_00612b10_vector *)self )->fn_00612b10( (CryptoPP::Integer *)first,
		(CryptoPP::Integer *)last, (CryptoPP::Integer *)dest );
}

inline void fn_00611f90_destroy( fn_0060f640_str* p )
{
	p->fn_0060f640_str::~fn_0060f640_str();
}

inline void fn_00611f90_destroy( fn_00611f90_port* p )
{
	p->m00.fn_0060f640_str::~fn_0060f640_str();
}

__forceinline fn_00611f90_port* fn_00611f90_copy( void* self, const fn_00611f90_port* first, const fn_00611f90_port* last, fn_00611f90_port* dest )
{
	for ( ; first != last; ++dest, ++first )
		fn_00613d90( (fn_00612b50_vector::entry *)dest, (fn_00612b50_vector::entry *)first );
	return dest;
}

// MATCH-ONLY: the library's vector, as far as 0x00611f90 expands it.
template<class T>
class fn_00611f90_vector
{
public:
	typedef const T*	const_iterator;

	fn_00611f90_vector( const fn_00611f90_vector& other )
		: allocator( other.allocator )
	{
		_First = allocator.allocate( other.size(), (void *)0 );
		_Last = fn_00611f90_copy( this, other.begin(), other.end(), _First );
		_End = _Last;
	}
	~fn_00611f90_vector()
	{
		destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
	}
	T*	begin() { return _First; }
	T*	end() { return _Last; }
	const_iterator	begin() const { return _First; }
	const_iterator	end() const { return _Last; }
	unsigned int	size() const { return _First == 0 ? 0 : _Last - _First; }

private:
	void	destroy( T* first, T* last )
	{
		for ( ; first != last; ++first )
			fn_00611f90_destroy( first );
	}

	std::allocator<T>	allocator;
	T	*_First, *_Last, *_End;
};

// HYPOTHESIS: the kinds of connection are 0x006104d0's: 1 IP, 2 IPX, 3 modem, 4 serial, 6 DPSim. The
// type of the handler is a guess from the call through slot 1; 0x006104d0 has the same handler.
//
//
//
// MATCH-ONLY: the kind is the map's key through fn_006111e0_key's conversion, as in 0x006111e0.
// FUNCTION: STARFLEETOP 0x00611f90
long fn_0060f950_Object::fn_00611f90( fn_0060f640_str* device, fn_0060f640_str* address, int port )
{
	if ( g_00c3b630 && field_40 == 3 && fn_00611f90_differs( *address, "HOST" ) )
		return fn_00617960( fn_00611eb0() );
	fn_00618830_owner* connection = (fn_00618830_owner *)( *(fn_00611f90_map *)&field_5c )[ (const fn_006111e0_key &)field_40 ];
	try
	{
		switch ( field_40 )
		{
		case 1:
		{
			fn_00619190_owner* target = connection->m_1c;
			if ( address->fn_0060f6e0() )
				target->fn_00618990( address->fn_0060f6d0(), port );
			else
				target->fn_00618990( "", port );
			break;
		}
		case 2:
			connection->m_1c->fn_00618b40();
			break;
		case 3:
		{
			fn_00619190_owner* target = connection->m_1c;
			fn_00611f90_vector<fn_0060f640_str> modems( *(fn_00611f90_vector<fn_0060f640_str> *)target->fn_00619190() );
			fn_0060f640_str modem;
			for ( fn_0060f640_str* it = modems.begin(); it != modems.end(); ++it )
			{
				if ( device->fn_0060f6f0( *it ) )
				{
					*(CryptoPP::Integer*)&modem = *(const CryptoPP::Integer*)it;
					break;
				}
			}
			if ( fn_00611670_equal( *address, "HOST" ) )
				target->fn_00618df0( modem, g_00c3b638_Owner::g_00c3b638 );
			else
			{
				if ( field_bc )
					( (fn_00610860_Object *)field_bc )->v3( 0x14b8 );
				target->fn_00618df0( modem, *address );
			}
			break;
		}
		case 4:
		{
			fn_00619190_owner* target = connection->m_1c;
			fn_00611f90_vector<fn_00611f90_port> ports( *(fn_00611f90_vector<fn_00611f90_port> *)target->fn_00619190() );
			fn_00611f90_port serial;
			for ( fn_00611f90_port* it = ports.begin(); it != ports.end(); ++it )
			{
				if ( device->fn_0060f6f0( it->m00 ) )
				{
					serial = *it;
					break;
				}
			}
			target->fn_006191a0( &serial, 12, 0, 0, 4 );
			break;
		}
		case 6:
			( (fn_00614510_owner *)this )->fn_00614510( 1 );
			break;
		}
	}
	catch ( fn_00616000_Error& e )
	{
		fn_006123b0( e.v1() );
		return 2;
	}
	long hr = fn_00614630( field_40 );
	if ( field_40 == 3 && fn_00611f90_differs( *address, "HOST" ) )
	{
		hr = fn_00611eb0();
		if ( !g_00c3b630 )
			g_00c3b630 = true;
	}
	return fn_00617960( hr );
}
