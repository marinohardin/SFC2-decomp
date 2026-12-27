// Unit:      unsorted/fn_006D4000.cpp
// Functions: 0x006d4050 to 0x006d4ee0, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <set>
#include <new>
#include <time.h>
#include <windows.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006e19b0_object.h"

// HYPOTHESIS: the _Min of a tree, as 0x00672510: a node starts with its left pointer and has its
// nil flag at +0x15; the node's value type is not known.
// FUNCTION: STARFLEETOP 0x006d4050
char **fn_006d4050(char **node)
{
	while (!(*node)[0x15])
		node = (char **)*node;
	return node;
}

// HYPOTHESIS: the value 0x006d4130 copies is a counted pointer, its count at +4 of the object.
class fn_006d4130_ref
{
public:
	fn_006d4130_ref( long* value ) :
		m_00( value ? ( ::InterlockedIncrement( value + 1 ), value ) : 0 )
	{
	}

	long* m_00;
};

// The library's _Construct for that value.
// FUNCTION: STARFLEETOP 0x006d4130
void fn_006d4130(unsigned long *_P, const unsigned long& _V)
{
	new ( (void*)_P ) fn_006d4130_ref( *(long* const*)&_V );
}

// HYPOTHESIS: the tree's value type is not known; a stand-in of its size (0x4 bytes) stands for it.
class fn_006d4160_elem
{
public:
	int	m_0;
	bool operator<( const fn_006d4160_elem & other ) const { return m_0 < other.m_0; }
};

typedef std::set<fn_006d4160_elem>::_Imp fn_006d4160_tree;

// MATCH-ONLY: the library's _Inc (<xtree>) as an inline specialization, so that the copy below
// expands it; the header's own is defined out of the class and stays a call.
template<> inline void fn_006d4160_tree::iterator::_Inc()
{
	if ( !_Isnil( _Right( _Ptr ) ) )
		_Ptr = _Min( _Right( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Right( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		if ( _Right( _Ptr ) != _P )
			_Ptr = _P;
	}
}

// HYPOTHESIS: the library's std::_Distance over the iterators of a tree of 0x4-byte values.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
namespace std
{
// FUNCTION: STARFLEETOP 0x006d4160
template<> void _Distance( set<fn_006d4160_elem>::iterator _F, set<fn_006d4160_elem>::iterator _L, unsigned int& _N )
{
	for ( ; _F != _L; ++_F )
		++_N;
}
}

// HYPOTHESIS: the class of 0x006efb00; only the call is known.
class fn_006efb00_object
{
public:
	void fn_006efb00( char* begin, unsigned int used, char* current, unsigned int left );
};

// HYPOTHESIS: a shared block of bytes and a position in it; the members' names.
struct fn_006d43f0_block
{
	const void* data() const { return m_08; }
	long size() const { return m_0c; }

	char m_00[ 0x8 ];
	char* m_08;
	int m_0c;
};

class fn_006d43f0_object
{
public:
	char* data() const { return field_08 ? field_08->m_08 : 0; }
	unsigned int used() const { return field_08 ? field_0c : 0; }
	char* current() const { return field_08 ? field_08->m_08 + field_0c : 0; }
	unsigned int left() const { return field_08 ? field_08->m_0c - field_0c : 0; }
	bool fn_006d4340();
	void fn_006d43f0( fn_006efb00_object* target );

	// HYPOTHESIS: the second slot takes the block apart and says whether it could.
	virtual void fn_vfunction0();
	virtual bool fn_vfunction1( WONAPI::fn_006e16c0_object& buffer );

	char m_04[ 0x4 ];
	fn_006d43f0_block* field_08;
	unsigned short field_0c;
	char m_0e[ 0x18 - 0xe ];
	bool field_18;
};

// MATCH-ONLY: never called; for 0x006d4340. VC6 ends the first function of a unit that has an
// exception frame with a jump to the shared tail, and the later ones with a copy of it, as the
// original does. To be deleted when a function with a frame is written above it.
void fn_006d4340_frame( fn_006efb00_object* target )
{
	try
	{
		target->fn_006efb00( 0, 0, 0, 0 );
	}
	catch( ... )
	{
	}
}

// Takes the block apart; it is valid when that worked and left bytes behind the position reached.
// HYPOTHESIS: not exact: the 0x88 bytes to the end of the catch block agree; the analysis lists
// the code after it (0x006d43c8) as a function of its own, so the rest is not compared.
// FUNCTION: STARFLEETOP 0x006d4340
bool fn_006d43f0_object::fn_006d4340()
{
	bool valid = false;
	if( field_08 )
	{
		try
		{
			WONAPI::fn_006e16c0_object buffer( field_08->data(), field_08->size() );
			valid = fn_vfunction1( buffer );
			if( valid )
			{
				field_0c = (unsigned short)reinterpret_cast< fn_006e19b0_object& >( buffer ).m00;
				if( reinterpret_cast< fn_006e19b0_object& >( buffer ).m08 <= field_0c )
					valid = false;
			}
		}
		catch( ... )
		{
		}
	}
	field_18 = valid;
	return field_18;
}

// Passes the block, split at the position, to the target.
// HYPOTHESIS: not exact: the original tests the block once for the first two arguments and keeps
// the position in other registers; here each argument tests it again.
// FUNCTION: STARFLEETOP 0x006d43f0
void fn_006d43f0_object::fn_006d43f0( fn_006efb00_object* target )
{
	target->fn_006efb00( data(), used(), current(), left() );
}

// HYPOTHESIS: something that expires: the time at +0x14, valid only with the flag at +0x18.
class fn_006d4450_object
{
public:
	bool fn_006d4450( int margin );

	char m_00[ 0x14 ];
	int field_14;
	bool field_18;
};

// True when there is no expiry or it falls within the margin from now.
// FUNCTION: STARFLEETOP 0x006d4450
bool fn_006d4450_object::fn_006d4450( int margin )
{
	if( !field_18 )
		return true;
	return field_14 <= time( 0 ) + margin;
}

#include "unsorted/fn_006dd420_tree.h"
extern template class std::_Tree< fn_006dbcb0_Value, fn_006dbcb0_Value, std::set< fn_006dbcb0_Value >::_Kfn, std::less< fn_006dbcb0_Value >, std::allocator< fn_006dbcb0_Value > >;	// MATCH-ONLY: emitted by unsorted/fn_006DD000.cpp
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006dd800_Tree.h"

// HYPOTHESIS: the value the call at 0x006de330 destroys; its class is not known.
#include "unsorted/fn_006de330_type.h"




// HYPOTHESIS: a library tree with the erase 0x006dd420; its _Erase is 0x006dd800.
class fn_006d4a00_tree : public fn_006dd420_tree
{
public:
	void	fn_006d4a00();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006dd800_Tree *)this)->fn_006dd800( (fn_006dd800_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006de330_type *)&_Value( root ))->fn_006de330( 0 );
			_Freenode( root );
		}
	}
	// MATCH-ONLY: the library's range erase, which ends in the begin() the original shares
	// between its trees (0x006dc5c0).
	fn_006dc5c0_tree::iterator	eraseRange( iterator first, iterator last )
	{
		if ( size() == 0 || first != begin() || last != end() )
		{
			while ( first != last )
				erase( first++ );
			return *(fn_006dc5c0_tree::iterator *)&first;
		}
		else
		{
			eraseNodes( _Root() );
			_Root() = _Nil, _Size = 0;
			_Lmost() = _Head, _Rmost() = _Head;
			return ( (fn_006dc5c0_tree *)this )->begin();
		}
	}
	// MATCH-ONLY: the library's ~_Tree.
	void	destroy()
	{
		eraseRange( begin(), end() );
		_Freenode( _Head );
		_Head = 0, _Size = 0;
		_Freenode( _Nil );
		_Nil = 0;
	}
};

// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006d4a00
void fn_006d4a00_tree::fn_006d4a00()
{
	destroy();
}

#include "unsorted/fn_006dc5d0_Tree.h"
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006e0530_lock.h"

// HYPOTHESIS: a counted pointer, the count at +4 of the object; the original expands its release.
template< class T > class fn_006d4b60_ref
{
public:
	static T* addref( T* object )
	{
		return object ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 ), object ) : 0;
	}
	fn_006d4b60_ref( const fn_006d4b60_ref& other ) :
		m_00( addref( other.m_00 ) )
	{
	}
	~fn_006d4b60_ref()
	{
		if( m_00 )
			release( m_00 );
	}
	T* get() const { return m_00; }
	void clear()
	{
		if( m_00 != 0 )
		{
			if( m_00 )
				release( m_00 );
			m_00 = 0;
		}
	}
	// MATCH-ONLY: the assignment where the original calls the release (0x0046de63).
	void assign( T* object )
	{
		if( m_00 != object )
		{
			if( m_00 )
				m_00->fn_0046de63();
			m_00 = object ? ( ::InterlockedIncrement( reinterpret_cast< LONG* >( object ) + 1 ), object ) : 0;
		}
	}
	static void release( T* object )
	{
		if( ::InterlockedDecrement( reinterpret_cast< LONG* >( object ) + 1 ) <= 0 )
			delete object;
	}

	T* m_00;
};

// HYPOTHESIS: an operation that waits for the connection; it is given the connection's object.
class fn_006d4b60_waiter : public fn_006e0520_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > field_3c;
};

// HYPOTHESIS: the operation that makes the connection; its result is the object at +0x119c.
class fn_006d4b60_operation : public fn_006e0520_owner
{
public:
	const fn_006d4b60_ref< fn_0046de63_Object >& object() const { return field_119c; }
	int result() const { return m30; }

	char m_3c[ 0x119c - 0x3c ];
	fn_006d4b60_ref< fn_0046de63_Object > field_119c;
};

// MATCH-ONLY: the library's clear, over the range erase the original calls (0x006dc5d0).
class fn_006d4b60_tree : public fn_006dc5d0_Tree
{
public:
	void clear() { fn_006dc5d0( begin(), end() ); }
};

// HYPOTHESIS: the class of 0x006d4b60 to 0x006d4ee0 and of 0x006d5090: a lock, a set of
// waiting operations and the two operations that run. Its name and first members are not known.
class fn_006d4b60_owner
{
public:
	void fn_006d4b60( fn_006e0520_owner* ended );
	void fn_006d4d60( fn_006e0520_owner* op );
	void fn_006d4e50();
	void fn_006d4ee0();
	void fn_006d5090( int a1, int a2 );

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	fn_006d4b60_tree field_20;
	fn_006d4b60_ref< fn_006e0520_owner > field_34;
	fn_006d4b60_ref< fn_006e0520_owner > field_38;
	int field_3c;
};

// Ends the first operation: hands its object and result to every waiting one.
// FUNCTION: STARFLEETOP 0x006d4b60
void fn_006d4b60_owner::fn_006d4b60( fn_006e0520_owner* ended )
{
	fn_006e0530_lock lock( &field_08 );
	if( ended != field_34.get() )
		return;
	fn_006d4b60_operation* op = static_cast< fn_006d4b60_operation* >( ended );
	fn_006d4b60_ref< fn_0046de63_Object > object = op->object();
	for( fn_006dc5d0_Tree::iterator i = field_20.begin(); i != field_20.end(); ++i )
	{
		fn_006d4b60_waiter* waiter = *(fn_006d4b60_waiter* const*)&*i;
		waiter->field_3c.assign( object.m_00 );
		waiter->fn_006e0530( op->result() );
	}
	field_20.clear();
	field_34.clear();
	field_3c = op->result();
	fn_006d4ee0();
}

// Forgets the second operation when it ends, and goes on unless it was stopped.
// FUNCTION: STARFLEETOP 0x006d4d60
void fn_006d4b60_owner::fn_006d4d60( fn_006e0520_owner* op )
{
	fn_006e0530_lock lock( &field_08 );
	if( op != field_38.m_00 )
		return;
	field_38.clear();
	if( op->m30 == 0x186a2 )
		return;
	fn_006d5090( 0, -1 );
}

// Stops the second operation.
// FUNCTION: STARFLEETOP 0x006d4e50
void fn_006d4b60_owner::fn_006d4e50()
{
	fn_006e0530_lock lock( &field_08 );
	if( field_38.m_00 )
	{
		field_38.m_00->fn_006e0520();
		field_38.clear();
	}
}
