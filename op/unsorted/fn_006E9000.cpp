// Unit:      unsorted/fn_006E9000.cpp
// Functions: 0x006e9190 to 0x006e9b60, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#include <stdio.h>
#include <new>
#include <set>
#include <list>
#include <string>
#include "unsorted/fn_0046de63_Object.h"
#include "unsorted/fn_006e87b0_block.h"
#include "unsorted/WONAPI__GetDirOp.h"
#include "unsorted/tElement_006dbc40.h"

namespace WONAPI { template<class T> class SmartPtr; }
class fn_006dbaf0_Value;

// Takes a directory reply apart (unsorted/fn_006E8000.cpp).
int fn_006e8820( const void* data, long size, std::list< WONAPI::SmartPtr< fn_006dbaf0_Value > >& entries );

#include "unsorted/fn_006e9590_tree.h"

// HYPOTHESIS: a tree iterator's increment (_Inc); the nil flag is at +0x29 and the tree's value
// is not known.
struct fn_006e9ac0_node
{
	fn_006e9ac0_node* _Left;
	fn_006e9ac0_node* _Parent;
	fn_006e9ac0_node* _Right;
	char value[0x1d];
	char _Isnil;
};

class fn_006e9ac0_owner
{
public:
	void fn_006e9ac0();
	fn_006e9ac0_node* _Ptr;
};

// MATCH-ONLY: the iterator's increment is claimed at 0x006e9ac0 under another name; this only
// passes the call in 0x006e96a0 on to it.
template<> inline void std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::iterator::_Inc()
{
	((fn_006e9ac0_owner*)this)->fn_006e9ac0();
}

// HYPOTHESIS: a std::map tree's _Erase(node): the links are at +0 and +8, the value at +0xc and the
// nil node at +8 of the tree. Its class is not known.
struct fn_006e9a80_Node
{
	fn_006e9a80_Node* left;
	fn_006e9a80_Node* parent;
	fn_006e9a80_Node* right;
	char value[4];
};

class fn_006e9a80_Tree
{
public:
	int field_0;
	int field_4;
	fn_006e9a80_Node* field_8;
	void fn_006e9a80(fn_006e9a80_Node* node);
};

template<> std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::iterator std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::erase( iterator _P );

// MATCH-ONLY: the library's _Erase over the node routine claimed at 0x006e9a80 and the value's deleting
// destructor (0x006e9b10), by the names they are claimed with; 0x006e9190 expands it.
template<> inline void std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::_Erase( _Nodeptr _X )
{
	for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
	{
		( (fn_006e9a80_Tree *)this )->fn_006e9a80( (fn_006e9a80_Node *)_Right( _Y ) );
		_Y = _Left( _Y );
		( (fn_006e9b10_object *)&_Value( _X ) )->fn_006e9b10( 0 );
		_Freenode( _X );
	}
}

// Empties the list of entries and the tree.
// HYPOTHESIS: the entries are counted pointers, released through 0x006dbc40.
// FUNCTION: STARFLEETOP 0x006e9190
void WONAPI::GetDirOp::fn_006e9190()
{
	( (std::list<tElement_006dbc40> *)&field_104 )->clear();
	( (std::set<fn_006e96a0_elem> *)field_110 )->clear();
}

// HYPOTHESIS: a counted pointer held in a list; its classes are not known.
class fn_006e9530_element
{
public:
	~fn_006e9530_element() { if( m_00 ) m_00->fn_0046de63(); }

	fn_0046de63_Object* m_00;
};

// HYPOTHESIS: the destructor of that list, written as a member of a class derived from it.
class fn_006e9530_list : public std::list<fn_006e9530_element>
{
public:
	void fn_006e9530();
};

// The library's destructor of that list, with its range erase expanded.
// MATCH-ONLY: written out, so that it calls the single-element erase claimed at 0x006e9640.
template<> inline std::list<fn_006e9640_element>::~list()
{
	iterator _F = begin(), _L = end();
	while ( _F != _L )
		( (fn_006e9640_list *)this )->fn_006e9640( _F++ );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// HYPOTHESIS: the members of the tree's value (0x1c bytes); the class's name is not known.
class fn_006e9290_value
{
public:
	std::wstring m_00;
	std::list<fn_006e9640_element> m_10;
};

// MATCH-ONLY: destroys the value's string at the end of its scope, or when the list's destructor
// throws, as the compiler does for a member in a destructor.
class fn_006e9290_string_scope
{
public:
	fn_006e9290_string_scope( fn_006e9290_value* value ) : m_value( value ) {}
	~fn_006e9290_string_scope() { m_value->m_00.~basic_string(); }

	fn_006e9290_value* m_value;
};

// MATCH-ONLY: the destructor of the value, written as a member because its callers name it so; VC6
// does not expand the value's own destructor here.
// FUNCTION: STARFLEETOP 0x006e9290
void fn_006e9b10_object::fn_006e9290()
{
	fn_006e9290_string_scope scope( (fn_006e9290_value *)this );
	( (fn_006e9290_value *)this )->m_10.~list();
}

// HYPOTHESIS: the reply is the block of bytes at +0xd8; its entries are appended to the list.
// FUNCTION: STARFLEETOP 0x006e94f0
int WONAPI::GetDirOp::fn_006e94f0()
{
	const fn_006e87b0_block& reply = *(const fn_006e87b0_block *)&field_80[0xd8 - 0x80];
	return fn_006e8820( reply.bytes(), reply.size(),
		*(std::list< WONAPI::SmartPtr< fn_006dbaf0_Value > > *)&field_104 );
}

// FUNCTION: STARFLEETOP 0x006e9530
void fn_006e9530_list::fn_006e9530()
{
	erase( begin(), end() );
	_Freenode( _Head );
	_Head = 0, _Size = 0;
}

// FUNCTION: STARFLEETOP 0x006e9590
fn_006e9590_Tree::iterator fn_006e9590_Tree::fn_006e9590( iterator _F, iterator _L )
{
	if ( size() == 0 || _F != begin() || _L != end() )
	{
		while ( _F != _L )
			erase( _F++ );
		return ( _F );
	}
	else
	{
		_Nodeptr _X = _Root();
		for ( _Nodeptr _Y = _X; _Y != _Nil; _X = _Y )
		{
			( (fn_006e9a80_Tree *)this )->fn_006e9a80( (fn_006e9a80_Node *)_Right( _Y ) );
			_Y = _Left( _Y );
			( (fn_006e9b10_object *)&_Value( _X ) )->fn_006e9290();
			_Freenode( _X );
		}
		_Root() = _Nil, _Size = 0;
		_Lmost() = _Head, _Rmost() = _Head;
		return ( begin() );
	}
}

// FUNCTION: STARFLEETOP 0x006e9640
fn_006e9640_list::iterator fn_006e9640_list::fn_006e9640( iterator _P )
{
	_Nodeptr _S = ( _P++ )._Mynode();
	_Acc::_Next( _Acc::_Prev( _S ) ) = _Acc::_Next( _S );
	_Acc::_Prev( _Acc::_Next( _S ) ) = _Acc::_Prev( _S );
	allocator.destroy( &_Acc::_Value( _S ) );
	_Freenode( _S );
	--_Size;
	return ( _P );
}

// HYPOTHESIS: the library's single-element tree erase (<xtree>), for the tree of that value.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x006e96a0
template<> std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::iterator std::_Tree<fn_006e96a0_elem, fn_006e96a0_elem, std::set<fn_006e96a0_elem>::_Kfn, std::less<fn_006e96a0_elem>, std::allocator<fn_006e96a0_elem> >::erase( iterator _P )
{
	_Nodeptr _X;
	_Nodeptr _Y = ( _P++ )._Mynode();
	_Nodeptr _Z = _Y;
	if ( _Left( _Y ) == _Nil )
		_X = _Right( _Y );
	else if ( _Right( _Y ) == _Nil )
		_X = _Left( _Y );
	else
		_Y = _Min( _Right( _Y ) ), _X = _Right( _Y );
	if ( _Y != _Z )
	{
		_Parent( _Left( _Z ) ) = _Y;
		_Left( _Y ) = _Left( _Z );
		if ( _Y == _Right( _Z ) )
			_Parent( _X ) = _Y;
		else
		{
			_Parent( _X ) = _Parent( _Y );
			_Left( _Parent( _Y ) ) = _X;
			_Right( _Y ) = _Right( _Z );
			_Parent( _Right( _Z ) ) = _Y;
		}
		if ( _Root() == _Z )
			_Root() = _Y;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _Y;
		else
			_Right( _Parent( _Z ) ) = _Y;
		_Parent( _Y ) = _Parent( _Z );
		std::swap( _Color( _Y ), _Color( _Z ) );
		_Y = _Z;
	}
	else
	{
		_Parent( _X ) = _Parent( _Y );
		if ( _Root() == _Z )
			_Root() = _X;
		else if ( _Left( _Parent( _Z ) ) == _Z )
			_Left( _Parent( _Z ) ) = _X;
		else
			_Right( _Parent( _Z ) ) = _X;
		if ( _Lmost() != _Z )
			;
		else if ( _Right( _Z ) == _Nil )
			_Lmost() = _Parent( _Z );
		else
			_Lmost() = _Min( _X );
		if ( _Rmost() != _Z )
			;
		else if ( _Left( _Z ) == _Nil )
			_Rmost() = _Parent( _Z );
		else
			_Rmost() = _Max( _X );
	}
	if ( _Color( _Y ) == _Black )
	{
		while ( _X != _Root() && _Color( _X ) == _Black )
			if ( _X == _Left( _Parent( _X ) ) )
			{
				_Nodeptr _W = _Right( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Lrotate( _Parent( _X ) );
					_W = _Right( _Parent( _X ) );
				}
				if ( _Color( _Left( _W ) ) == _Black && _Color( _Right( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Right( _W ) ) == _Black )
					{
						_Color( _Left( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Rrotate( _W );
						_W = _Right( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Right( _W ) ) = _Black;
					_Lrotate( _Parent( _X ) );
					break;
				}
			}
			else
			{
				_Nodeptr _W = _Left( _Parent( _X ) );
				if ( _Color( _W ) == _Red )
				{
					_Color( _W ) = _Black;
					_Color( _Parent( _X ) ) = _Red;
					_Rrotate( _Parent( _X ) );
					_W = _Left( _Parent( _X ) );
				}
				if ( _Color( _Right( _W ) ) == _Black && _Color( _Left( _W ) ) == _Black )
				{
					_Color( _W ) = _Red;
					_X = _Parent( _X );
				}
				else
				{
					if ( _Color( _Left( _W ) ) == _Black )
					{
						_Color( _Right( _W ) ) = _Black;
						_Color( _W ) = _Red;
						_Lrotate( _W );
						_W = _Left( _Parent( _X ) );
					}
					_Color( _W ) = _Color( _Parent( _X ) );
					_Color( _Parent( _X ) ) = _Black;
					_Color( _Left( _W ) ) = _Black;
					_Rrotate( _Parent( _X ) );
					break;
				}
			}
		_Color( _X ) = _Black;
	}
	_Destval( &_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x006e9a80
void fn_006e9a80_Tree::fn_006e9a80(fn_006e9a80_Node* node)
{
	for (fn_006e9a80_Node* y = node; y != field_8; node = y) {
		fn_006e9a80(y->right);
		y = y->left;
		((fn_006e9b10_object*)node->value)->fn_006e9290();
		operator delete(node);
	}
}

// FUNCTION: STARFLEETOP 0x006e9ac0
void fn_006e9ac0_owner::fn_006e9ac0()
{
	if (!_Ptr->_Right->_Isnil)
	{
		fn_006e9ac0_node* x = _Ptr->_Right;
		while (!x->_Left->_Isnil)
			x = x->_Left;
		_Ptr = x;
	}
	else
	{
		fn_006e9ac0_node* y;
		while (_Ptr == (y = _Ptr->_Parent)->_Right)
			_Ptr = y;
		if (_Ptr->_Right != y)
			_Ptr = y;
	}
}

// FUNCTION: STARFLEETOP 0x006e9b10
void *fn_006e9b10_object::fn_006e9b10( unsigned int flags )
{
	fn_006e9290();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of std::ctype<unsigned short>::id, written out: the compiler
// gives its own copy a stray library line, so it cannot be claimed by symbol. The destructor is the
// empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006e9b50
void fn_006e9b50()
{
	atexit( fn_004bd431 );
}

// The name of a network status code.
// HYPOTHESIS: no difference from the original is known. The harness compares only the first 2,463
// bytes (functions.csv leaves out eight case bodies, which it lists as functions of their own), so
// the last four cases, the default and the jump tables are compared by eye only. The size of the
// static buffer is not known.
// FUNCTION: STARFLEETOP 0x006e9b60
const char* fn_006e9b60( long status )
{
	static char s_unknown[32];

	switch( status )
	{
		case 0: return "WS_Success";

		case -1: return "WS_CommServ_Failure";
		case -2: return "WS_CommServ_NotAvailable";
		case -3: return "WS_CommServ_NotAllowed";
		case -4: return "WS_CommServ_InvalidParameters";
		case -5: return "WS_CommServ_AlreadyExists";
		case -6: return "WS_CommServ_MessageExceedsMax";
		case -7: return "WS_CommServ_SessionNotFound";
		case -8: return "WS_CommServ_NotAuthorized";
		case -9: return "WS_CommServ_ResourcesLow";
		case -10: return "WS_CommServ_NoPortAvailable";
		case -11: return "WS_CommServ_TimedOut";
		case -12: return "WS_CommServ_NotSupported";
		case -13: return "WS_CommServ_DecryptionFailed";
		case -14: return "WS_CommServ_InvalidSessionId";
		case -15: return "WS_CommServ_InvalidSequenceNumber";
		case -16: return "WS_CommServ_InvalidMessage";
		case -17: return "WS_CommServ_BehindFirewall";
		case -18: return "WS_CommServ_BadPeerCertificate";
		case -19: return "WS_CommServ_ExpiredPeerCertificate";

		case -1199: return "WS_DirServ_FailureStart";
		case -1200: return "WS_DirServ_DirNotFound";
		case -1201: return "WS_DirServ_ServiceNotFound";
		case -1202: return "WS_DirServ_DirExists";
		case -1203: return "WS_DirServ_ServiceExists";
		case -1204: return "WS_DirServ_DirIsFull";
		case -1205: return "WS_DirServ_AlreadyConnected";
		case -1206: return "WS_DirServ_EntityTooLarge";
		case -1207: return "WS_DirServ_MaxDataObjects";
		case -1208: return "WS_DirServ_BadDataOffset";
		case -1209: return "WS_DirServ_InvalidPath";
		case -1210: return "WS_DirServ_InvalidGetFlags";
		case -1211: return "WS_DirServ_InvalidKey";
		case -1212: return "WS_DirServ_InvalidMode";
		case -1213: return "WS_DirServ_InvalidLifespan";
		case -1214: return "WS_DirServ_InvalidDataObject";
		case -1215: return "WS_DirServ_NoDataObjects";
		case -1216: return "WS_DirServ_DataObjectExists";
		case -1217: return "WS_DirServ_DataObjectNotFound";
		case -1218: return "WS_DirServ_InvalidACLType";
		case -1219: return "WS_DirServ_PermissionExists";
		case -1220: return "WS_DirServ_PermissionNotFound";
		case -1221: return "WS_DirServ_MaxPermissions";
		case -1222: return "WS_DirServ_NoACLs";

		case -1499: return "WS_AuthServ_FailureStart";
		case -1500: return "WS_AuthServ_BadPubKeyBlock";
		case -1501: return "WS_AuthServ_BadCDKey";
		case -1502: return "WS_AuthServ_CDKeyBanned";
		case -1503: return "WS_AuthServ_CDKeyInUse";
		case -1504: return "WS_AuthServ_CRCFailed";
		case -1505: return "WS_AuthServ_UserExists";
		case -1506: return "WS_AuthServ_UserNotFound";
		case -1507: return "WS_AuthServ_BadPassword";
		case -1508: return "WS_AuthServ_InvalidUserName";
		case -1509: return "WS_AuthServ_BadCommunity";
		case -1510: return "WS_AuthServ_InvalidCDKey";
		case -1511: return "WS_AuthServ_NotInCommunity";
		case -1512: return "WS_AuthServ_UserSeqInUse";

		case -1899: return "WS_EventServ_FailureStart";
		case -1900: return "WS_EventServ_BufferingError";
		case -1901: return "WS_EventServ_InvalidDateTime";
		case -1902: return "WS_EventServ_InvalidDataType";

		case -1999: return "WS_RoutingServ_FailureStart";
		case -2000: return "WS_RoutingServ_ClientAlreadyExists";
		case -2001: return "WS_RoutingServ_ClientAlreadyRegistered";
		case -2002: return "WS_RoutingServ_ClientAlreadySpectator";
		case -2003: return "WS_RoutingServ_ClientDoesNotExist";
		case -2004: return "WS_RoutingServ_GroupAlreadyExists";
		case -2005: return "WS_RoutingServ_GroupDoesNotExist";
		case -2006: return "WS_RoutingServ_HostRefused";
		case -2007: return "WS_RoutingServ_HostResponseTimeout";
		case -2008: return "WS_RoutingServ_InvalidPassword";
		case -2009: return "WS_RoutingServ_MustBeClient";
		case -2010: return "WS_RoutingServ_MustBeHost";
		case -2011: return "WS_RoutingServ_MustBeHostOrSuccessor";
		case -2012: return "WS_RoutingServ_NotValidOnHost";
		case -2013: return "WS_RoutingServ_ObjectAlreadyExists";
		case -2014: return "WS_RoutingServ_ObjectDoesNotExist";
		case -2015: return "WS_RoutingServ_ObjectTooLarge";
		case -2016: return "WS_RoutingServ_ReconnectImpossible";
		case -2017: return "WS_RoutingServ_RegistrationClosed";
		case -2018: return "WS_RoutingServ_RegistrationAlreadyClosed";
		case -2019: return "WS_RoutingServ_RegistrationAlreadyOpen";
		case -2020: return "WS_RoutingServ_ServerFull";
		case -2021: return "WS_RoutingServ_SubscriptionAlreadyExists";
		case -2022: return "WS_RoutingServ_SubscriptionDoesNotExist";
		case -2024: return "WS_RoutingServ_ClientBanned";
		case -2026: return "WS_RoutingServ_ClientAlreadyBanned";
		case -2027: return "WS_RoutingServ_ClientNotBanned";
		case -2028: return "WS_RoutingServ_ClientAlreadyInvited";
		case -2029: return "WS_RoutingServ_ClientNotInvited";
		case -2030: return "WS_RoutingServ_OffsetTooLarge";
		case -2031: return "WS_RoutingServ_ClientRegistrationPending";
		case -2032: return "WS_RoutingServ_HostAlreadyExists";
		case -2033: return "WS_RoutingServ_HostDoesNotExist";
		case -2034: return "WS_RoutingServ_NotEligible";
		case -2035: return "WS_RoutingServ_SpectatorsNotAllowed";
		case -2036: return "WS_RoutingServ_GroupIsPermanent";
		case -2037: return "WS_RoutingServ_ClientMuted";
		case -2038: return "WS_RoutingServ_ClientAlreadyMuted";
		case -2039: return "WS_RoutingServ_ClientNotMuted";
		case -2040: return "WS_RoutingServ_MustBeHostOrModerator";

		case -2500: return "WS_RoutingServG2_BlankNamesNotAllowed";
		case -2501: return "WS_RoutingServG2_CaptainRejectedYou";
		case -2502: return "WS_RoutingServG2_ClientAlreadyBanned";
		case -2503: return "WS_RoutingServG2_ClientAlreadyExists";
		case -2504: return "WS_RoutingServG2_ClientAlreadyInGroup";
		case -2505: return "WS_RoutingServG2_ClientAlreadyMuted";
		case -2506: return "WS_RoutingServG2_ClientAlreadyRegistered";
		case -2507: return "WS_RoutingServG2_ClientBanned";
		case -2508: return "WS_RoutingServG2_ClientDoesNotExist";
		case -2509: return "WS_RoutingServG2_ClientNotBanned";
		case -2510: return "WS_RoutingServG2_ClientNotInGroup";
		case -2511: return "WS_RoutingServG2_ClientNotInvited";
		case -2512: return "WS_RoutingServG2_ClientNotMuted";
		case -2513: return "WS_RoutingServG2_ClientNotPermitted";
		case -2514: return "WS_RoutingServG2_ConnectFailure";
		case -2515: return "WS_RoutingServG2_DuplicateDataObject";
		case -2516: return "WS_RoutingServG2_GroupAlreadyClaimed";
		case -2517: return "WS_RoutingServG2_GroupAlreadyExists";
		case -2518: return "WS_RoutingServG2_GroupClosed";
		case -2519: return "WS_RoutingServG2_GroupDeleted";
		case -2520: return "WS_RoutingServG2_GroupDoesNotExist";
		case -2521: return "WS_RoutingServG2_GroupFull";
		case -2522: return "WS_RoutingServG2_GuestNamesReserved";
		case -2523: return "WS_RoutingServG2_InvalidContentType";
		case -2524: return "WS_RoutingServG2_InvalidPassword";
		case -2525: return "WS_RoutingServG2_InvalidWONUserId";
		case -2526: return "WS_RoutingServG2_LoginTypeNotSupported";
		case -2527: return "WS_RoutingServG2_MustBeAdmin";
		case -2528: return "WS_RoutingServG2_MustBeAuthenticated";
		case -2529: return "WS_RoutingServG2_MustBeCaptain";
		case -2530: return "WS_RoutingServG2_MustBeCaptainOrModerator";
		case -2531: return "WS_RoutingServG2_MustBeClient";
		case -2532: return "WS_RoutingServG2_MustBeModerator";
		case -2533: return "WS_RoutingServG2_MustBeOwner";
		case -2534: return "WS_RoutingServG2_MustBeSelf";
		case -2535: return "WS_RoutingServG2_MustBeVisible";
		case -2536: return "WS_RoutingServG2_NoPendingJoin";
		case -2537: return "WS_RoutingServG2_NoUsernameInCertificate";
		case -2538: return "WS_RoutingServG2_ObjectDoesNotExist";
		case -2539: return "WS_RoutingServG2_ObserversNotAllowed";
		case -2540: return "WS_RoutingServG2_OffsetTooLarge";
		case -2541: return "WS_RoutingServG2_Pending";
		case -2542: return "WS_RoutingServG2_ServerFull";
		case -2543: return "WS_RoutingServG2_ShutdownTimerAlreadyExists";
		case -2544: return "WS_RoutingServG2_ShutdownTimerDoesNotExist";
		case -2545: return "WS_RoutingServG2_SubscriptionAlreadyExists";
		case -2546: return "WS_RoutingServG2_SubscriptionDoesNotExist";
		case -2547: return "WS_RoutingServG2_SubscriptionDoesNotExists";

		case -2600: return "WS_ProfileServ_ProfileDoesNotExist";
		case -2601: return "WS_ProfileServ_UserNotFound";
		case -2602: return "WS_ProfileServ_AgeRangeNotFound";
		case -2603: return "WS_ProfileServ_CountryNotFound";
		case -2604: return "WS_ProfileServ_PartySeqAlreadySet";
		case -2605: return "WS_ProfileServ_EmailAlreadyUsed";
		case -2606: return "WS_ProfileServ_NewsletterEntryExists";
		case -2607: return "WS_ProfileServ_PartySourceEntryExists";
		case -2608: return "WS_ProfileServ_BadWONUserPassword";
		case -2609: return "WS_ProfileServ_WONUserAlreadyExists";
		case -2610: return "WS_ProfileServ_DatabaseError";
		case -2611: return "WS_ProfileServ_InvalidWONUserName";
		case -2612: return "WS_ProfileServ_AccountCreationDisabled";
		case -2613: return "WS_ProfileServ_OtherError";
		case -2614: return "WS_ProfileServ_UnfoundNewsletterName";
		case -2615: return "WS_ProfileServ_TooManyNewsletters";
		case -2616: return "WS_ProfileServ_NoNewslettersProvided";
		case -2617: return "WS_ProfileServ_RemoveNewsLettersFailed";

		case 10004: return "WS_WSAEINTR";
		case 10009: return "WS_WSAEBADF";
		case 10013: return "WS_WSAEACCES";
		case 10014: return "WS_WSAEFAULT";
		case 10022: return "WS_WSAEINVAL";
		case 10024: return "WS_WSAEMFILE";
		case 10035: return "WS_WSAEWOULDBLOCK";
		case 10036: return "WS_WSAEINPROGRESS";
		case 10037: return "WS_WSAEALREADY";
		case 10038: return "WS_WSAENOTSOCK";
		case 10039: return "WS_WSAEDESTADDRREQ";
		case 10040: return "WS_WSAEMSGSIZE";
		case 10041: return "WS_WSAEPROTOTYPE";
		case 10042: return "WS_WSAENOPROTOOPT";
		case 10043: return "WS_WSAEPROTONOSUPPORT";
		case 10044: return "WS_WSAESOCKTNOSUPPORT";
		case 10045: return "WS_WSAEOPNOTSUPP";
		case 10046: return "WS_WSAEPFNOSUPPORT";
		case 10047: return "WS_WSAEAFNOSUPPORT";
		case 10048: return "WS_WSAEADDRINUSE";
		case 10049: return "WS_WSAEADDRNOTAVAIL";
		case 10050: return "WS_WSAENETDOWN";
		case 10051: return "WS_WSAENETUNREACH";
		case 10052: return "WS_WSAENETRESET";
		case 10053: return "WS_WSAECONNABORTED";
		case 10054: return "WS_WSAECONNRESET";
		case 10055: return "WS_WSAENOBUFS";
		case 10056: return "WS_WSAEISCONN";
		case 10057: return "WS_WSAENOTCONN";
		case 10058: return "WS_WSAESHUTDOWN";
		case 10059: return "WS_WSAETOOMANYREFS";
		case 10060: return "WS_WSAETIMEDOUT";
		case 10061: return "WS_WSAECONNREFUSED";
		case 10062: return "WS_WSAELOOP";
		case 10063: return "WS_WSAENAMETOOLONG";
		case 10064: return "WS_WSAEHOSTDOWN";
		case 10065: return "WS_WSAEHOSTUNREACH";
		case 10066: return "WS_WSAENOTEMPTY";
		case 10067: return "WS_WSAEPROCLIM";
		case 10068: return "WS_WSAEUSERS";
		case 10069: return "WS_WSAEDQUOT";
		case 10070: return "WS_WSAESTALE";
		case 10071: return "WS_WSAEREMOTE";
		case 10091: return "WS_WSASYSNOTREADY";
		case 10092: return "WS_WSAVERNOTSUPPORTED";
		case 10093: return "WS_WSANOTINITIALISED";
		case 10101: return "WS_WSAEDISCON";

		case 100000: return "WS_Pending";
		case 100001: return "WS_TimedOut";
		case 100002: return "WS_Killed";
		case 100003: return "WS_Incomplete";
		case 100004: return "WS_None";
		case 100005: return "WS_AwaitingCompletion";
		case 100006: return "WS_InvalidMessage";
		case 100007: return "WS_FailedToOpenFile";
		case 100008: return "WS_FailedToWriteToFile";
		case 100009: return "WS_BlockMode_NotSupported";
		case 100010: return "WS_AsyncMode_NotSupported";
		case 100011: return "WS_AsyncSocket_InvalidSocket";
		case 100012: return "WS_AsyncSocket_PartialSendTo";
		case 100013: return "WS_AsyncSocket_StreamNotAllowed";
		case 100014: return "WS_AsyncSocket_DatagramNotAllowed";
		case 100015: return "WS_AsyncSocket_Shutdown";
		case 100016: return "WS_AsyncSocket_ConnectFailed";
		case 100017: return "WS_SocketOp_InvalidSocket";
		case 100018: return "WS_RecvMsg_InvalidLengthFieldSize";
		case 100019: return "WS_RecvMsg_InvalidMessageLength";
		case 100020: return "WS_PeerAuthClient_Challenge1DecryptFailure";
		case 100021: return "WS_PeerAuthClient_Challenge1InvalidSecretLen";
		case 100022: return "WS_PeerAuthClient_Challenge1InvalidSecretKey";
		case 100023: return "WS_PeerAuthClient_Challenge1CertificateUnpackFailure";
		case 100024: return "WS_PeerAuthClient_Challenge1CertificateVerifyFailure";
		case 100025: return "WS_PeerAuthClient_Challenge2EncryptFailure";
		case 100026: return "WS_PeerAuthClient_CompleteDecryptFailure";
		case 100027: return "WS_PeerAuthClient_CompleteInvalidSecretLen";
		case 100028: return "WS_PeerAuthClient_CompleteInvalidSecretKey";
		case 100029: return "WS_PeerAuthClient_InvalidServiceType";
		case 100030: return "WS_PeerAuthClient_UnexpectedChallenge";
		case 100031: return "WS_PeerAuthClient_InvalidMessage";
		case 100032: return "WS_PeerAuthClient_MsgUnpackFailure";
		case 100033: return "WS_PeerAuthServer_NotStarted";
		case 100034: return "WS_PeerAuthServer_InvalidServiceType";
		case 100035: return "WS_PeerAuthServer_UnexpectedRequest";
		case 100036: return "WS_PeerAuthServer_UnexpectedChallenge";
		case 100037: return "WS_PeerAuthServer_InvalidMessage";
		case 100038: return "WS_PeerAuthServer_MsgUnpackFailure";
		case 100039: return "WS_PeerAuthServer_InvalidAuthMode";
		case 100040: return "WS_PeerAuthServer_InvalidEncryptType";
		case 100041: return "WS_PeerAuthServer_InvalidClientCertificate";
		case 100042: return "WS_PeerAuthServer_ExpiredClientCertificate";
		case 100043: return "WS_PeerAuthServer_FailedToVerifyClientCertificate";
		case 100044: return "WS_PeerAuthServer_FailedToEncryptWithClientPubKey";
		case 100045: return "WS_PeerAuthServer_FailedToDecryptWithPrivateKey";
		case 100046: return "WS_PeerAuthServer_InvalidSecretA";
		case 100047: return "WS_PeerAuthServer_InvalidSecretB";
		case 100048: return "WS_PeerAuth_GetCertFailure";
		case 100049: return "WS_ServerReq_FailedAllServers";
		case 100050: return "WS_ServerReq_NoServersSpecified";
		case 100051: return "WS_ServerReq_NeedAuthContext";
		case 100052: return "WS_ServerReq_TryNextServer";
		case 100053: return "WS_ServerReq_Send";
		case 100054: return "WS_ServerReq_Recv";
		case 100055: return "WS_ServerReq_SessionExpired";
		case 100056: return "WS_ServerReq_GetCertFailure";
		case 100057: return "WS_GetCert_PubKeyEncryptFailure";
		case 100058: return "WS_GetCert_InvalidPubKeyReply";
		case 100059: return "WS_GetCert_InvalidLoginReply";
		case 100060: return "WS_GetCert_UnableToFindHashFile";
		case 100061: return "WS_GetCert_UnexpectedLoginChallenge";
		case 100062: return "WS_GetCert_NeedVerifierKey";
		case 100063: return "WS_GetCert_FailedToVerifyPubKeyBlock";
		case 100064: return "WS_AuthData_SetCertificateUnpackFailed";
		case 100065: return "WS_AuthData_SetPubKeyBlockUnpackFailed";
		case 100066: return "WS_AuthData_SetCertificateVerifyFailed";
		case 100067: return "WS_AuthData_SetPrivateKeyFailed";
		case 100068: return "WS_AuthSession_EncryptFailure";
		case 100069: return "WS_AuthSession_DecryptSessionIdMismatch";
		case 100070: return "WS_AuthSession_DecryptFailure";
		case 100071: return "WS_AuthSession_DecryptBadLen";
		case 100072: return "WS_AuthSession_DecryptInvalidSequenceNum";
		case 100073: return "WS_AuthSession_DecryptUnpackFailure";
		case 100074: return "WS_ServerConnection_RecvNotAllowedInAsyncMode";
		case 100075: return "WS_HTTP_InvalidHeader";
		case 100076: return "WS_HTTP_StatusError";
		case 100077: return "WS_HTTP_InvalidRedirect";
		case 100078: return "WS_HTTP_TooManyRedirects";
		case 100079: return "WS_GetMOTD_SysNotFound";
		case 100080: return "WS_GetMOTD_GameNotFound";
		case 100081: return "WS_BaseMsgRequest_NoRequest";
		case 100082: return "WS_BaseMsgRequest_UnpackFailure";
		case 100083: return "WS_BaseMsgRequest_BadHeaderType";
		case 100084: return "WS_RoutingOp_ReplyUnpackFailure";
		case 100085: return "WS_RoutingOp_DontWantReply";
		case 100086: return "WS_RoutingOp_NeedMoreReplies";
	}

	sprintf( s_unknown, "%d", status );
	return s_unknown;
}

// HYPOTHESIS: the atexit registration of another object file's copy of std::ctype<unsigned short>::id,
// written out as at 0x006e9b50.
// FUNCTION: STARFLEETOP 0x006ea9d0
void fn_006ea9d0()
{
	atexit( fn_004bd431 );
}
