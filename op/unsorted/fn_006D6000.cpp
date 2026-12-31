// Unit:      unsorted/fn_006D6000.cpp
// Functions: 0x006d6200 to 0x006d6fc0, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define FN_0046DE63_EXPANDED_5	// MATCH-ONLY: 0x006d68c0 and 0x006d6a10 expand the release, 0x006d6cf0 calls it
#include "unsorted/MapObject.h"
#include "unsorted/fn_006dc5c0_tree.h"
#include "unsorted/fn_006d6200_Value.h"
#include "unsorted/fn_006d4b60_owner.h"

// HYPOTHESIS: the counted object the value holds, which deletes itself at its last release.
class fn_006d6200_counted
{
public:
	virtual ~fn_006d6200_counted();
	void release()
	{
		if( ::InterlockedDecrement( &m_04 ) <= 0 )
			delete this;
	}

	LONG m_04;
};

// Lets go of the counted object in the value's second field.
// FUNCTION: STARFLEETOP 0x006d6200
void fn_006d6200_Value::fn_006d6200()
{
	if( field_4 )
		reinterpret_cast< fn_006d6200_counted* >( field_4 )->release();
}

#include <stdio.h>

#include "unsorted/fn_006d5c50_owner.h"
#include "unsorted/tObject_006e3240.h"

// HYPOTHESIS: the block's bytes and their number, none without a block.
inline const void* fn_006d6230_data( const tObject_006e15b0* block ) { return block ? block->m08 : 0; }
inline unsigned long fn_006d6230_size( const tObject_006e15b0* block ) { return block ? block->m0c : 0; }

// Writes the list to its file: the number of entries in a byte, then for each its number and the
// bytes of its block.
// FUNCTION: STARFLEETOP 0x006d6230
bool fn_006d5c50_owner::fn_006d6230()
{
	fn_006e0530_lock lock( &field_08 );
	FILE* file = fopen( field_80.c_str(), "wb" );
	if( !file )
		return false;
	unsigned char count = blocks().mList.size();
	fwrite( &count, 1, 1, file );
	for( std::list< tElement_006d6200 >::iterator i = blocks().mList.begin(); i != blocks().mList.end(); ++i )
	{
		fwrite( &(*i).field_0, 4, 1, file );
		fwrite( fn_006d6230_data( (*i).field_4 ), 1, fn_006d6230_size( (*i).field_4 ), file );
	}
	fclose( file );
	return true;
}

// Writes the blocks of the list, no more than 256, with their number in a byte in front.
// FUNCTION: STARFLEETOP 0x006d6320
void fn_006d5c50_owner::fn_006d6320( tObject_006e3240& buffer )
{
	fn_006e0530_lock lock( &field_08 );
	std::list< tElement_006d6200 >::iterator i = blocks().mList.begin();
	int where = buffer.m0c;
	unsigned char count = 0;
	buffer.FUN_006e3390( 1 );
	while( i != blocks().mList.end() && count < 256 )
	{
		buffer.FUN_006e33b0( fn_006d6230_data( (*i).field_4 ), fn_006d6230_size( (*i).field_4 ) );
		++i;
		count++;
	}
	buffer.FUN_006e3530( where, count );
}

#include <string.h>

#include "unsorted/fn_006d3290_tree.h"
#include "unsorted/fn_006d5fe0_value.h"
#include "unsorted/fn_006de350_type.h"
#include "unsorted/tObject_005d6a66.h"

// HYPOTHESIS: the list's element with the destructor the original expands: the time the block is
// dropped at, 0 while none is set, and the counted block, let go by 0x005d6a66.
class tElement_006d6540
{
public:
	long field_0;
	tObject_005d6a66 field_4;
};

// MATCH-ONLY: the library's push_front and erase, by the copies the original calls: the element's
// copy (0x006de0c0) and its deleting destructor (0x006de350).
class fn_006d6410_list : public std::list< tElement_006d6540 >
{
public:
	void push_front( const fn_006d5fe0_value& _X ) { insert( begin(), _X ); }
	iterator insert( iterator _P, const fn_006d5fe0_value& _X )
	{
		_Nodeptr _S = _P._Mynode();
		_Acc::_Prev( _S ) = buyNode( _S, _Acc::_Prev( _S ) );
		_S = _Acc::_Prev( _S );
		_Acc::_Next( _Acc::_Prev( _S ) ) = _S;
		fn_006de0c0( reinterpret_cast< fn_006d3290_tree::value_type* >( &_Acc::_Value( _S ) ),
			reinterpret_cast< const fn_006d3290_tree::value_type& >( _X ) );
		++_Size;
		return iterator( _S );
	}
	// The library's _Buynode without its test of the next node, which the original does not have.
	_Nodeptr buyNode( _Nodeptr _Narg, _Nodeptr _Parg )
	{
		_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
		_Acc::_Next( _S ) = _Narg;
		_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
		return _S;
	}
	// The library's erase, with the element's deleting destructor called.
	iterator eraseCalled( iterator _P )
	{
		_Nodeptr _S = ( _P++ )._Mynode();
		_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
		_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
		reinterpret_cast< fn_006de350_type* >( &_Acc::_Value( _S ) )->fn_006de350( 0 );
		_Freenode( _S );
		--_Size;
		return _P;
	}
	// The library's pop_back, with the element's destructor expanded.
	void popBack()
	{
		_Nodeptr _S = ( --end() )._Mynode();
		_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
		_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
		_Acc::_Value( _S ).field_4.~tObject_005d6a66();
		_Freenode( _S );
		--_Size;
	}
};

// Puts a block of eight bytes at the front of the list, with no time set, and writes the file.
// FUNCTION: STARFLEETOP 0x006d6410
void fn_006d5c50_owner::fn_006d6410( const void* data )
{
	fn_006e0530_lock lock( &field_08 );
	reinterpret_cast< fn_006d6410_list& >( blocks() ).push_front( fn_006d5fe0_value( 0, new tObject_006e15b0( data, 8, false ) ) );
	fn_006d6230();
}

// Takes the first block with these eight bytes and no time set out of the list, and writes the file.
// FUNCTION: STARFLEETOP 0x006d6540
void fn_006d5c50_owner::fn_006d6540( const void* data )
{
	fn_006e0530_lock lock( &field_08 );
	fn_006d6410_list& list = reinterpret_cast< fn_006d6410_list& >( blocks() );
	for( fn_006d6410_list::iterator i = list.begin(); i != list.end(); ++i )
	{
		if( (*i).field_0 == 0 && memcmp( fn_006d6230_data( reinterpret_cast< tElement_006d6200& >( *i ).field_4 ), data, 8 ) == 0 )
		{
			list.erase( i );
			fn_006d6230();
			return;
		}
	}
}

// Sets the time of each block that has none, takes out those whose time has come and the last ones
// until fewer than 256 are left, and writes the file.
// MATCH-ONLY: the list is written out at each use; through a reference VC6 allots other registers.
// FUNCTION: STARFLEETOP 0x006d6630
void fn_006d5c50_owner::fn_006d6630( long now, long delay )
{
	fn_006e0530_lock lock( &field_08 );
	if( field_ac == 0 )
		return;
	fn_006d6410_list::iterator i = reinterpret_cast< fn_006d6410_list& >( blocks() ).begin();
	while( i != reinterpret_cast< fn_006d6410_list& >( blocks() ).end() )
	{
		if( (*i).field_0 == 0 )
		{
			(*i).field_0 = now + delay + 120;
			++i;
		}
		else if( (*i).field_0 <= now )
			reinterpret_cast< fn_006d6410_list& >( blocks() ).eraseCalled( i++ );
		else
			++i;
	}
	while( reinterpret_cast< fn_006d6410_list& >( blocks() ).size() >= 256 )
		reinterpret_cast< fn_006d6410_list& >( blocks() ).popBack();
	fn_006d6230();
}

#include "unsorted/fn_006dcc50_Tree.h"

// HYPOTHESIS: a counted pointer at +0x5c, read and set under the lock at +8, and a tree with a place
// in it, as fn_006d5300_owner of fn_006D5000.cpp has them; whether it is that class is not known.
class fn_006d6780_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > fn_006d6780();
	void fn_006d67d0( fn_0046de63_Object* object );

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x44 - 0x20 ];
	fn_006dcc50_Tree field_44;
	fn_006dcc50_Tree::iterator field_58;
	fn_006d4b60_ref< fn_0046de63_Object > field_5c;
};

// FUNCTION: STARFLEETOP 0x006d6780
fn_006d4b60_ref< fn_0046de63_Object > fn_006d6780_owner::fn_006d6780()
{
	fn_006e0530_lock lock( &field_08 );
	return field_5c;
}

// Sets the counted pointer, empties the tree and puts the place back at its beginning.
// FUNCTION: STARFLEETOP 0x006d67d0
void fn_006d6780_owner::fn_006d67d0( fn_0046de63_Object* object )
{
	fn_006e0530_lock lock( &field_08 );
	field_5c.set( object );
	field_44.clear();
	field_58 = field_44.begin();
}

#include "unsorted/fn_006d6b60_tree.h"



#define WONAPI_AUTH_CERTIFICATE_MEMBERS
#include "unsorted/WONAPI__AuthCertificate.h"
#include "unsorted/tElement_006d56b0.h"

// FUNCTION: STARFLEETOP 0x006d6890
bool WONAPI::AuthCertificateBase::fn_006d6890( long first, long second, long third )
{
	return false;
}

// Name from the exe's RTTI. HYPOTHESIS: the members between the counted pointer and the list are
// not known; its destructor is the compiler's own.
namespace WONAPI { class AuthPubKeyBlock : public fn_006d68c0_base
	{
	public:
		char field_c[ 0x1c - 0xc ];
		std::list< tElement_006d56b0 > field_1c;
	};
}

// Name from the exe's RTTI. HYPOTHESIS: the members' types; its destructor is the compiler's own.
namespace WONAPI { class AuthPeerData : public WONAPI::RefCount
	{
	public:
		long field_4;	// HYPOTHESIS: the reference count
		fn_006d4b60_ref< fn_0046de63_Object > field_8;
		fn_006d4b60_ref< fn_0046de63_Object > field_c;
		fn_006d4b60_ref< fn_0046de63_Object > field_10;
		long field_14;
		fn_006d6a10_key field_18;
	};
}

// MATCH-ONLY: each of these makes this unit emit a class's vftable, and with it the class's two
// destructors.
// FUNCTION: STARFLEETOP 0x006d68a0 ??_GAuthCertificateBase@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d68c0 ??1AuthCertificateBase@WONAPI@@UAE@XZ

// MATCH-ONLY: the first destructor of a unit that expands the key's counts two unwind states more
// than the later ones; with this one in front, 0x006d68c0 counts them as the original does.
void fn_emit_006d68c0( fn_006d6a10_key* key )
{
	delete key;
}

WONAPI::AuthCertificateBase* fn_emit_006d68a0()
{
	return new WONAPI::AuthCertificateBase;
}

// FUNCTION: STARFLEETOP 0x006d69f0 ??_GAuthCertificate@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d6a10 ??1AuthCertificate@WONAPI@@UAE@XZ

WONAPI::AuthCertificate* fn_emit_006d69f0()
{
	return new WONAPI::AuthCertificate( 0, 0 );
}

// FUNCTION: STARFLEETOP 0x006d6b40 ??_GAuth2Certificate@WONAPI@@UAEPAXI@Z

WONAPI::Auth2Certificate* fn_emit_006d6b40()
{
	return new WONAPI::Auth2Certificate;
}

// The map's destructor.
// FUNCTION: STARFLEETOP 0x006d6b60
void fn_006d6b60_tree::fn_006d6b60()
{
	destroy();
}

#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_006dd840_Tree.h"

// HYPOTHESIS: the value the call at 0x006de350 destroys; its class is not known.
#include "unsorted/fn_006de350_type.h"




// HYPOTHESIS: a library tree with the erase 0x006d34a0; its _Erase is 0x006dd840.
class fn_006d6c20_tree : public fn_006d34a0_tree
{
public:
	void	fn_006d6c20();

	// MATCH-ONLY: the library's _Erase, which the original expanded here.
	void	eraseNodes( _Nodeptr root )
	{
		for ( _Nodeptr next = root; next != _Nil; root = next )
		{
			((fn_006dd840_Tree *)this)->fn_006dd840( (fn_006dd840_Node *)_Right( next ) );
			next = _Left( next );
			((fn_006de350_type *)&_Value( root ))->fn_006de350( 0 );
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
				((fn_006d34a0_Tree *)this)->fn_006d34a0( first++ );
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
// FUNCTION: STARFLEETOP 0x006d6c20
void fn_006d6c20_tree::fn_006d6c20()
{
	destroy();
}

// The destructor of the class whose vftable fn_emit_006d6b40 above brings.
// FUNCTION: STARFLEETOP 0x006d6cf0 ??1Auth2Certificate@WONAPI@@UAE@XZ

// MATCH-ONLY: as above, for the public key block and the peer data.
// FUNCTION: STARFLEETOP 0x006d6ed0 ??_GAuthPubKeyBlock@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d6ef0 ??1AuthPubKeyBlock@WONAPI@@UAE@XZ

WONAPI::AuthPubKeyBlock* fn_emit_006d6ed0()
{
	return new WONAPI::AuthPubKeyBlock;
}

// FUNCTION: STARFLEETOP 0x006d6fa0 ??_GAuthPeerData@WONAPI@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006d6fc0 ??1AuthPeerData@WONAPI@@UAE@XZ

WONAPI::AuthPeerData* fn_emit_006d6fa0()
{
	return new WONAPI::AuthPeerData;
}

// The library's begin() (<xtree>), the one copy the original's trees share. It is here, in the unit
// after its own, because the strings of fn_006DC000.cpp do not take the headers it needs.
// FUNCTION: STARFLEETOP 0x006dc5c0
template<> fn_006dc5c0_tree::iterator fn_006dc5c0_tree::begin()
{
	return ( iterator( _Lmost() ) );
}
