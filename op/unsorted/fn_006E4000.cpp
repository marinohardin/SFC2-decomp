// Unit:      unsorted/fn_006E4000.cpp
// Functions: 0x006e4150 to 0x006e4ff0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   network-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: these members of basic_string are called, never emitted here
#define XSTRING_OUT_OF_LINE_DESTRUCTOR
#define XSTRING_OUT_OF_LINE_GROW
#define XSTRING_OUT_OF_LINE_TIDY
#define TREF_006E15B0_EXPANDED	// MATCH-ONLY: 0x006e4d30 expands the release of the request
#include <map>
#include <string>
#include "unsorted/fn_0060ac82_tree.h"

// MATCH-ONLY: the library's default constructor, with the call of _Tidy( false ) that the original keeps
// where the header's _Tidy() is expanded.
inline std::basic_string<char, std::char_traits<char>, std::allocator<char> >::basic_string( const std::allocator<char>& _Al )
	: allocator( _Al )
{
	_Tidy( false );
}

// MATCH-ONLY: the original calls the library's _Construct of this pair out of line; the
// specialization is declared so that VC6 does not expand the template here.
namespace std {
template<> void _Construct(pair<const long, long> *_P, const pair<const long, long>& _V);
}

// MATCH-ONLY: the original calls the library's _Buynode at 0x00613bc0, one body for every tree of
// 8-byte values. It is called by the name of the char-to-long map's tree, which the address has;
// the member is protected, hence the class.
template<> std::map<char, long>::_Imp::_Nodeptr std::map<char, long>::_Imp::_Buynode(_Nodeptr _Parg, char _Carg);
struct fn_00613bc0_tree : public std::map<char, long>::_Imp
{
	fn_0060ac82_tree::node *buynode(fn_0060ac82_tree::node *_Parg, char _Carg)
		{ return ((fn_0060ac82_tree::node *)_Buynode((_Nodeptr)_Parg, _Carg)); }
};

inline fn_0060ac82_tree::node *fn_0060ac82_tree::_Buynode(node *_Parg, char _Carg)
{
	node *_S = (node *)operator new(1 * sizeof (node));
	_Parent(_S) = _Parg;
	_Color(_S) = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

inline void fn_0060ac82_tree::_Lrotate(node *_X)
{
	node *_Y = _Right(_X);
	_Right(_X) = _Left(_Y);
	if (_Left(_Y) != _Nil)
		_Parent(_Left(_Y)) = _X;
	_Parent(_Y) = _Parent(_X);
	if (_X == _Root())
		_Root() = _Y;
	else if (_X == _Left(_Parent(_X)))
		_Left(_Parent(_X)) = _Y;
	else
		_Right(_Parent(_X)) = _Y;
	_Left(_Y) = _X;
	_Parent(_X) = _Y;
}

inline void fn_0060ac82_tree::_Rrotate(node *_X)
{
	node *_Y = _Left(_X);
	_Left(_X) = _Right(_Y);
	if (_Right(_Y) != _Nil)
		_Parent(_Right(_Y)) = _X;
	_Parent(_Y) = _Parent(_X);
	if (_X == _Root())
		_Root() = _Y;
	else if (_X == _Right(_Parent(_X)))
		_Right(_Parent(_X)) = _Y;
	else
		_Left(_Parent(_X)) = _Y;
	_Right(_Y) = _X;
	_Parent(_X) = _Y;
}

// HYPOTHESIS: the library's insert(const value_type&) (<xtree>) of the timer table, with the
// first _Insert expanded and the last kept out of line.
// FUNCTION: STARFLEETOP 0x006e4150
fn_0060ac82_tree::_Pairib fn_0060ac82_tree::FUN_006e4150(const node::value& _V)
{
	node *_X = _Root();
	node *_Y = _Head;
	bool _Ans = true;
	while (_X != _Nil)
	{
		_Y = _X;
		_Ans = key_compare(_Kfn()(_V), _Key(_X));
		_X = _Ans ? _Left(_X) : _Right(_X);
	}
	if (m0c[0])
	{
		// MATCH-ONLY: _Insert(_X, _Y, _V) written out; the original expanded this call alone.
		node *_Z = ((fn_00613bc0_tree *)this)->buynode(_Y, _Red);
		_Left(_Z) = _Nil, _Right(_Z) = _Nil;
		std::_Construct((std::pair<const long, long> *)&_Value(_Z), (const std::pair<const long, long>&)_V);
		++_Size;
		if (_Y == _Head || _X != _Nil || key_compare(_Kfn()(_V), _Key(_Y)))
		{
			_Left(_Y) = _Z;
			if (_Y == _Head)
			{
				_Root() = _Z;
				_Rmost() = _Z;
			}
			else if (_Y == _Lmost())
				_Lmost() = _Z;
		}
		else
		{
			_Right(_Y) = _Z;
			if (_Y == _Rmost())
				_Rmost() = _Z;
		}
		for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red; )
			if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
			{
				_Y = _Right(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
				{
					_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X));
				}
				else
				{
					if (_X == _Right(_Parent(_X)))
					{
						_X = _Parent(_X);
						FUN_00556fd0(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					FUN_00558526(_Parent(_Parent(_X)));
				}
			}
			else
			{
				_Y = _Left(_Parent(_Parent(_X)));
				if (_Color(_Y) == _Red)
				{
					_Color(_Parent(_X)) = _Black;
					_Color(_Y) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					_X = _Parent(_Parent(_X));
				}
				else
				{
					if (_X == _Left(_Parent(_X)))
					{
						_X = _Parent(_X);
						FUN_00558526(_X);
					}
					_Color(_Parent(_X)) = _Black;
					_Color(_Parent(_Parent(_X))) = _Red;
					FUN_00556fd0(_Parent(_Parent(_X)));
				}
			}
		_Color(_Root()) = _Black;
		return (_Pairib(iterator(_Z), true));
	}
	iterator _P = iterator(_Y);
	if (!_Ans)
		;
	else if (_P == begin())
		return (_Pairib(FUN_006e4360(_X, _Y, _V), true));
	else
		_P.FUN_006d40d0();
	if (key_compare(_Key(_P._Mynode()), _Kfn()(_V)))
		return (_Pairib(FUN_006e4360(_X, _Y, _V), true));
	return (_Pairib(_P, false));
}

// HYPOTHESIS: the library's _Insert (<xtree>) of the timer table, with both rotations expanded.
// FUNCTION: STARFLEETOP 0x006e4360
fn_0060ac82_tree::iterator fn_0060ac82_tree::FUN_006e4360(node *_X, node *_Y, const node::value& _V)
{
	node *_Z = _Buynode(_Y, _Red);
	_Left(_Z) = _Nil, _Right(_Z) = _Nil;
	std::_Construct((std::pair<const long, long> *)&_Value(_Z), (const std::pair<const long, long>&)_V);
	++_Size;
	if (_Y == _Head || _X != _Nil || key_compare(_Kfn()(_V), _Key(_Y)))
	{
		_Left(_Y) = _Z;
		if (_Y == _Head)
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if (_Y == _Lmost())
			_Lmost() = _Z;
	}
	else
	{
		_Right(_Y) = _Z;
		if (_Y == _Rmost())
			_Rmost() = _Z;
	}
	for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red; )
		if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
		{
			_Y = _Right(_Parent(_Parent(_X)));
			if (_Color(_Y) == _Red)
			{
				_Color(_Parent(_X)) = _Black;
				_Color(_Y) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_X = _Parent(_Parent(_X));
			}
			else
			{
				if (_X == _Right(_Parent(_X)))
				{
					_X = _Parent(_X);
					_Lrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_Rrotate(_Parent(_Parent(_X)));
			}
		}
		else
		{
			_Y = _Left(_Parent(_Parent(_X)));
			if (_Color(_Y) == _Red)
			{
				_Color(_Parent(_X)) = _Black;
				_Color(_Y) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_X = _Parent(_Parent(_X));
			}
			else
			{
				if (_X == _Left(_Parent(_X)))
				{
					_X = _Parent(_X);
					_Rrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_Lrotate(_Parent(_Parent(_X)));
			}
		}
	_Color(_Root()) = _Black;
	return (iterator(_Z));
}

inline fn_005d9441_tree::node *fn_005d9441_tree::_Buynode(node *_Parg, char _Carg)
{
	node *_S = (node *)operator new(1 * sizeof (node));
	_Parent(_S) = _Parg;
	_Color(_S) = _Carg;
	_S->_Isnil = 0;
	return (_S);
}

inline void fn_005d9441_tree::_Lrotate(node *_X)
{
	node *_Y = _Right(_X);
	_Right(_X) = _Left(_Y);
	if (_Left(_Y) != _Nil)
		_Parent(_Left(_Y)) = _X;
	_Parent(_Y) = _Parent(_X);
	if (_X == _Root())
		_Root() = _Y;
	else if (_X == _Left(_Parent(_X)))
		_Left(_Parent(_X)) = _Y;
	else
		_Right(_Parent(_X)) = _Y;
	_Left(_Y) = _X;
	_Parent(_X) = _Y;
}

inline void fn_005d9441_tree::_Rrotate(node *_X)
{
	node *_Y = _Left(_X);
	_Left(_X) = _Right(_Y);
	if (_Right(_Y) != _Nil)
		_Parent(_Right(_Y)) = _X;
	_Parent(_Y) = _Parent(_X);
	if (_X == _Root())
		_Root() = _Y;
	else if (_X == _Right(_Parent(_X)))
		_Right(_Parent(_X)) = _Y;
	else
		_Left(_Parent(_X)) = _Y;
	_Right(_Y) = _X;
	_Parent(_X) = _Y;
}

// HYPOTHESIS: the library's _Insert (<xtree>) of the second tree, with both rotations expanded.
// FUNCTION: STARFLEETOP 0x006e45b0
fn_005d9441_tree::iterator fn_005d9441_tree::FUN_006e45b0(node *_X, node *_Y, const value_type& _V)
{
	node *_Z = _Buynode(_Y, _Red);
	_Left(_Z) = _Nil, _Right(_Z) = _Nil;
	FUN_006e4860(&_Value(_Z), _V);
	++_Size;
	if (_Y == _Head || _X != _Nil || key_compare(_Kfn()(_V), _Key(_Y)))
	{
		_Left(_Y) = _Z;
		if (_Y == _Head)
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if (_Y == _Lmost())
			_Lmost() = _Z;
	}
	else
	{
		_Right(_Y) = _Z;
		if (_Y == _Rmost())
			_Rmost() = _Z;
	}
	for (_X = _Z; _X != _Root() && _Color(_Parent(_X)) == _Red; )
		if (_Parent(_X) == _Left(_Parent(_Parent(_X))))
		{
			_Y = _Right(_Parent(_Parent(_X)));
			if (_Color(_Y) == _Red)
			{
				_Color(_Parent(_X)) = _Black;
				_Color(_Y) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_X = _Parent(_Parent(_X));
			}
			else
			{
				if (_X == _Right(_Parent(_X)))
				{
					_X = _Parent(_X);
					_Lrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_Rrotate(_Parent(_Parent(_X)));
			}
		}
		else
		{
			_Y = _Left(_Parent(_Parent(_X)));
			if (_Color(_Y) == _Red)
			{
				_Color(_Parent(_X)) = _Black;
				_Color(_Y) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_X = _Parent(_Parent(_X));
			}
			else
			{
				if (_X == _Left(_Parent(_X)))
				{
					_X = _Parent(_X);
					_Rrotate(_X);
				}
				_Color(_Parent(_X)) = _Black;
				_Color(_Parent(_Parent(_X))) = _Red;
				_Lrotate(_Parent(_Parent(_X)));
			}
		}
	_Color(_Root()) = _Black;
	return (iterator(_Z));
}

// HYPOTHESIS: the library's _Init (<xtree>) of the second tree; no caller is known, the node
// layout is the evidence.
// FUNCTION: STARFLEETOP 0x006e4800
void fn_005d9441_tree::fn_006e4800()
{
	_Nil = _Buynode(0, _Black);
	_Nil->_Isnil = 1;
	_Left(_Nil) = 0, _Right(_Nil) = 0;
	_Head = _Buynode(_Nil, _Red);
	_Left(_Head) = _Head, _Right(_Head) = _Head;
	_Size = 0;
}

// FUNCTION: STARFLEETOP 0x006e4860
void FUN_006e4860(fn_005d9441_tree::value_type *_P, const fn_005d9441_tree::value_type& _V)
{
	new ((void *)_P) fn_005d9441_tree::value_type(_V);
}

// HYPOTHESIS: the class is unknown; only the offsets and sizes written are known.
class fn_006e48d0_object
{
public:
	void fn_006e48d0();

	char field_00[0x8c];
	char field_8c;
	char pad8d[0x0b];
	long field_98;
	char pad9c[0x40];
	short field_dc;
	char padde[0x02];
	long field_e0;
	char pade4[0x04];
	char field_e8;
};

// FUNCTION: STARFLEETOP 0x006e48d0
void fn_006e48d0_object::fn_006e48d0()
{
	field_8c = 2;
	field_dc = 0;
	field_e0 = 0;
	field_e8 = 1;
	field_98 = -1;
}

#define DETECTFIREWALLOP_MEMBERS
#define WONAPI_SERVERREQUESTOP_EXPANDED	// MATCH-ONLY: 0x006e4950 is made from the members
#include "unsorted/DetectFirewallOp.h"
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/fn_006e19b0_object.h"
#include "unsorted/tObject_006e3240.h"
#include "unsorted/WONAPI__BlockingSocket.h"
#include "unsorted/fn_006cdf80_owner.h"

// FUNCTION: STARFLEETOP 0x006e4900
WONAPI::DetectFirewallOp::DetectFirewallOp( fn_0046de63_object* servers ) :
	WONAPI::ServerRequestOp( (fn_0046de63_Object*)servers )
{
	( (fn_006e48d0_object*)this )->fn_006e48d0();
}

// The compiler's deleting destructor, of the implicit destructor.
// FUNCTION: STARFLEETOP 0x006e4930 ??_GDetectFirewallOp@WONAPI@@UAEPAXI@Z

// The compiler's own destructor, with those of the members and bases expanded.
// FUNCTION: STARFLEETOP 0x006e4950 ??1DetectFirewallOp@WONAPI@@UAE@XZ

#include "unsorted/fn_006e4af0_object.h"

// FUNCTION: STARFLEETOP 0x006e4af0
fn_006e4af0_object::~fn_006e4af0_object()
{
}

// Opens a socket on the port to test and listens there, then goes on with the base's function. Ends
// with the error when either fails.
// MATCH-ONLY: the casts reach the callees on the classes they are claimed on.
// FUNCTION: STARFLEETOP 0x006e4bc0
void WONAPI::DetectFirewallOp::fn_006e4bc0()
{
	if ( field_e8 )
	{
		( (fn_006d4b60_ref< fn_006e0520_owner >*)&field_e4 )->set( (fn_006e0520_owner*)new WONAPI::BlockingSocket( 0 ) );
		int error = ( (fn_006d4b60_ref< fn_006cdf80_owner >*)&field_e4 )->get()->fn_006ce1e0( field_dc, false );
		if ( error )
		{
			( (fn_006e0520_owner*)this )->fn_006e0530( error );
			return;
		}
		error = ( (fn_006d4b60_ref< fn_006cdf80_owner >*)&field_e4 )->get()->fn_006ce420( 5 );
		if ( error )
		{
			( (fn_006e0520_owner*)this )->fn_006e0530( error );
			return;
		}
		field_dc = ( (fn_006d4b60_ref< fn_006cdf80_owner >*)&field_e4 )->get()->fn_006cdf90();
	}
	fn_006df6d0();
}

// FUNCTION: STARFLEETOP 0x006e4ce0
void WONAPI::DetectFirewallOp::fn_006e4ce0()
{
	if ( field_e4.m_00 )
	{
		field_e4.m_00->fn_vfunction1();
		( (fn_006d4b60_ref< fn_006e0520_owner >*)&field_e4 )->clear();
	}
}

// Makes the request: the port to test and the number at +0x90, among fixed numbers.
// HYPOTHESIS: the members at +0x8c and +0x90 are the base's; what they are is not known.
// HYPOTHESIS: WONAPI::WriteBuffer and tObject_006e3240 are one class under two names; the casts
// call the members where they are claimed.
// FUNCTION: STARFLEETOP 0x006e4d30
int WONAPI::DetectFirewallOp::fn_006e4d30()
{
	WONAPI::WriteBuffer buffer( field_88[ 0x8c - 0x88 ] );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e33f0( 5 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 3 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( 1 );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3420( field_dc );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3400( true );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3430( *(unsigned long*)&field_88[ 0x90 - 0x88 ] );
	reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3400( false );
	field_d4.set( reinterpret_cast< fn_0046de63_Object* >(
		reinterpret_cast< tObject_006e3240& >( buffer ).FUN_006e3570().mPtr ) );
	return 0x186d6;
}

// HYPOTHESIS: the reply is the counted byte block at +0xd8; what the three numbers read from it
// are is not known.
// FUNCTION: STARFLEETOP 0x006e4e70
int WONAPI::DetectFirewallOp::fn_006e4e70()
{
	tRef_006e15b0& reply = *(tRef_006e15b0*)field_d8;
	WONAPI::fn_006e16c0_object buffer( reply.mPtr ? reply.mPtr->m08 : 0, reply.mPtr ? reply.mPtr->m0c : 0 );
	fn_006e19b0_object& reader = reinterpret_cast< fn_006e19b0_object& >( buffer );
	unsigned char kind = reader.fn_006e19b0();
	short first = reader.fn_006e19c0();
	short second = reader.fn_006e19c0();
	if ( kind == 5 && first == 3 && second == 2 )
		return reader.fn_006e19c0();
	return 0x186d4;
}

#include <string>
#include "unsorted/fn_006e8520_owner.h"
#include "unsorted/fn_006dc5c0_tree.h"

#include "unsorted/fn_006e4ef0_tree.h"
















































































// The tree's destructor.
// FUNCTION: STARFLEETOP 0x006e4ef0
void fn_006e4ef0_tree::fn_006e4ef0()
{
	destroy();
}

#include "unsorted/WONAPI__AsyncOpWithTracker.h"

// The compiler's deleting destructor; 0x005d90f6 is the implicit destructor it calls.
// FUNCTION: STARFLEETOP 0x006e4fc0 ??_GAsyncOpWithTracker@WONAPI@@UAEPAXI@Z

// MATCH-ONLY: exists only to make this unit emit the class's vftable and with it the deleting
// destructor above; not a function of the original.
void fn_emit_006e4fc0()
{
	new WONAPI::AsyncOpWithTracker;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
// FUNCTION: STARFLEETOP 0x006e4fe0
int fn_006e4fe0(int a1)
{
	return a1;
}

// Declared as defined elsewhere, so this unit only calls them (0x0057aa2e, 0x00450d17).
namespace std
{
string operator+( const char* _L, const string& _R );
template<> string __cdecl operator+(const string& _L, const char* _R);
}

// MATCH-ONLY: a temporary std::string whose destructor is expanded; with the library's own class this
// unit would emit a copy of the claimed one (0x005f762d). It is the library's _Tidy( true ) written out.
class fn_006e4ff0_text
{
public:
	~fn_006e4ff0_text()
	{
		if ( m_ptr == 0 )
			;
		else if ( refcnt( m_ptr ) == 0 || refcnt( m_ptr ) == std::string::_FROZEN )
			m_allocator.deallocate( m_ptr - 1, m_res + 2 );
		else
			--refcnt( m_ptr );
		m_ptr = 0, m_len = 0, m_res = 0;
	}
	const std::string& get() const { return *reinterpret_cast< const std::string* >( this ); }

private:
	static unsigned char& refcnt( const char* p ) { return ( (unsigned char*)p )[ -1 ]; }

	std::allocator< char > m_allocator;
	char* m_ptr;
	unsigned int m_len, m_res;
};

// The two operators, with that class as the result.
typedef std::string ( __cdecl *fn_006e4ff0_prefix )( const char*, const std::string& );
typedef std::string ( __cdecl *fn_006e4ff0_suffix )( const std::string&, const char* );
#define fn_006e4ff0_PREFIX( _S, _T ) \
	( ( fn_006e4ff0_text ( __cdecl * )( const char*, const std::string& ) )(fn_006e4ff0_prefix)std::operator+ )( _S, _T )
#define fn_006e4ff0_SUFFIX( _T, _S ) \
	( ( fn_006e4ff0_text ( __cdecl * )( const std::string&, const char* ) )(fn_006e4ff0_suffix)std::operator+ )( _T, _S )

#define WONAPI_GETMOTDOP_MEMBERS
#include "unsorted/WONAPI__GetMOTDOp.h"

// Keeps the text it is given and makes the names of the two files the downloads are stored in.
// FUNCTION: STARFLEETOP 0x006e4ff0
WONAPI::GetMOTDOp::GetMOTDOp( const void* param_1 )
{
	field_80 = *(const std::string*)param_1;
	field_a4[ 0 ] = "_wonsysmotd.txt";
	field_a4[ 1 ] = fn_006e4ff0_SUFFIX( fn_006e4ff0_PREFIX( "_won", *(const std::string*)param_1 ).get(), "motd.txt" ).get();
}
