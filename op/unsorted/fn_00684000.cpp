// Unit:      unsorted/fn_00684000.cpp
// Functions: 0x00684120 to 0x00684d30, 21 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TVISNOTIFIEE_FN_00684900	// MATCH-ONLY: this unit holds the body
#include <new>
#include <utility>
#include "Tiger/tstring.h"
#include <map>
#include "unsorted/fn_006353f0_tree.h"
#define TOBJBASE_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: this unit emits no copy of it
#include "unsorted/fn_00684500_Tree.h"
#define TVISSTATEOBJECT_INLINE_CONSTRUCTOR	// MATCH-ONLY: 0x00684a70 expands its base's constructor
#define TVISSTATEOBJECT_STATE_MEMBERS 1	// tObjBase's slot 15 returns a bool

// The library tree's single erase, for the map of request queues.
// FUNCTION: STARFLEETOP 0x00684120
template<> inline fn_00684120_tree::iterator fn_00684120_tree::erase( iterator _P )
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
	// The value's destructor is folded with this pair's (0x006358d0).
	std::_Destroy( (std::pair< const tString, int >*)&_Value( _Y ) );
	_Freenode( _Y );
	--_Size;
	return ( _P );
}

// FUNCTION: STARFLEETOP 0x00684500
void fn_00684500_Tree::fn_00684500(fn_00684500_Node* node)
{
    for (fn_00684500_Node* y = node; y != field_8; node = y) {
        fn_00684500(y->right);
        y = y->left;
        node->value.~pair();
        operator delete(node);
    }
}

class tVisObject;
typedef tVisObject *(*fn_00683b30_factory)();

// HYPOTHESIS: the map of the control factories by name (0x00c69304), which 0x00683b30 fills.
typedef std::map< tString, fn_00683b30_factory, less_ss > fn_00683b30_map;

// MATCH-ONLY: declared as a specialization before its use below, so that VC6 calls it.
namespace std
{
template<> void _Construct( std::pair< const tString, fn_00683b30_factory >* _P, const std::pair< const tString, fn_00683b30_factory >& _V );	// 0x00684890
}

// The library's _Insert (<xtree>) of that map, which its insert (0x00683ef0) calls.
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00684540
template<> fn_00683b30_map::_Imp::iterator fn_00683b30_map::_Imp::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	_Consval( &_Value( _Z ), _V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _Kfn()( _V ), _Key( _Y ) ) )
	{
		_Left( _Y ) = _Z;
		if ( _Y == _Head )
		{
			_Root() = _Z;
			_Rmost() = _Z;
		}
		else if ( _Y == _Lmost() )
			_Lmost() = _Z;
	}
	else
	{
		_Right( _Y ) = _Z;
		if ( _Y == _Rmost() )
			_Rmost() = _Z;
	}
	for ( _X = _Z; _X != _Root() && _Color( _Parent( _X ) ) == _Red; )
		if ( _Parent( _X ) == _Left( _Parent( _Parent( _X ) ) ) )
		{
			_Y = _Right( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Right( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Lrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Rrotate( _Parent( _Parent( _X ) ) );
			}
		}
		else
		{
			_Y = _Left( _Parent( _Parent( _X ) ) );
			if ( _Color( _Y ) == _Red )
			{
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Y ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_X = _Parent( _Parent( _X ) );
			}
			else
			{
				if ( _X == _Left( _Parent( _X ) ) )
				{
					_X = _Parent( _X );
					_Rrotate( _X );
				}
				_Color( _Parent( _X ) ) = _Black;
				_Color( _Parent( _Parent( _X ) ) ) = _Red;
				_Lrotate( _Parent( _Parent( _X ) ) );
			}
		}
	_Color( _Root() ) = _Black;
	return ( iterator( _Z ) );
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Insert above. Not a function of
// the original.
struct fn_emit_00684540 : public fn_00683b30_map::_Imp { void use( _Nodeptr node, const value_type& value ); };
#pragma inline_depth( 0 )
void fn_emit_00684540::use( _Nodeptr node, const value_type& value ) { _Insert( node, node, value ); }
#pragma inline_depth()

// The library tree's members of the map the symbol table names, keyed by tString with an int.
typedef std::map< tString, int, less_ss >::_Imp fn_006373b0_tree;
// FUNCTION: STARFLEETOP 0x00684790
template<> fn_006373b0_tree::_Nodeptr fn_006373b0_tree::_Lbound( const tString& _Kv ) const
{
	_Nodeptr _X = _Root();
	_Nodeptr _Y = _Head;
	while ( _X != _Nil )
		if ( key_compare( _Key( _X ), _Kv ) )
			_X = _Right( _X );
		else
			_Y = _X, _X = _Left( _X );
	return ( _Y );
}

// MATCH-ONLY: with inline expansion off, makes this unit emit the _Lbound above. Not a function of
// the original.
struct fn_00684790_use : public fn_006373b0_tree { void use( const tString& key ); };
#pragma inline_depth( 0 )
void fn_00684790_use::use( const tString& key ) { _Lbound( key ); }
#pragma inline_depth()

// The library tree's iterator steps for the map of request queues.
// FUNCTION: STARFLEETOP 0x006847e0
template<> void fn_00684120_tree::iterator::_Dec()
{
	if ( _Color( _Ptr ) == _Red && _Parent( _Parent( _Ptr ) ) == _Ptr )
		_Ptr = _Right( _Ptr );
	else if ( !_Isnil( _Left( _Ptr ) ) )
		_Ptr = _Max( _Left( _Ptr ) );
	else
	{
		_Nodeptr _P;
		while ( _Ptr == _Left( _P = _Parent( _Ptr ) ) )
			_Ptr = _P;
		_Ptr = _P;
	}
}

// FUNCTION: STARFLEETOP 0x00684840
template<> void fn_00684120_tree::iterator::_Inc()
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

// The library's std::_Construct for the value of the map of control factories.
namespace std
{
// FUNCTION: STARFLEETOP 0x00684890
template<> void _Construct( std::pair< const tString, fn_00683b30_factory >* _P, const std::pair< const tString, fn_00683b30_factory >& _V )
{
	new ( (void*)_P ) std::pair< const tString, fn_00683b30_factory >( _V );
}
}

#include "unsorted/fn_006848e0_object.h"







// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006848e0
fn_006848e0_object *fn_006848e0_object::fn_006848e0( unsigned char flags )
{
	value.~pair();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

#include "unsorted/tFleetEntry.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tConnectManager.h"

// MATCH-ONLY: the original inlines this into 0x00684940; the copy at 0x004a0384 is not claimed.
inline void tNotifiee::fn_004a0384()
{
	if ( field_0x4 )
		field_0x4->fn_00671410( this );
	field_0x4 = 0;
}

bool fn_006739b0( tNotifiee *aNotifiee, const char *aName );

// FUNCTION: STARFLEETOP 0x00684900
void tVisNotifiee::fn_00684900( const char *name )
{
	fn_006739b0( this, name );
}

// FUNCTION: STARFLEETOP 0x00684920
void tVisNotifiee::fn_00684920( const tString &name )
{
	fn_006739b0( this, ((tString &)name).mCharStr() );
}

// FUNCTION: STARFLEETOP 0x00684940
tVisNotifiee::~tVisNotifiee()
{
	const char *name = m08.mCharStr();
	if ( g_00c68b94 )
		g_00c68b94->fn_00671c80( this, name );
}

#include "unsorted/tAsset.h"
#include "Tiger/tStream.h"
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100

// FUNCTION: STARFLEETOP 0x006849d0
void tVisObject::fn_006849d0( int a )
{
	if ( a == field_60 )
		return;
	if ( field_60 )
	{
		g_00c69100.fn_006773e0( field_60 );
		field_60 = 0;
		field_4C = 0;
	}
	field_4C = 0;
	if ( a )
	{
		c_tScrollBar_FieldA8 *image = g_00c69100.fn_006770a0( a );
		if ( image )
		{
			field_60 = a;
			fn_0067cf70( (c_tObjBase_Field4C *)image, ( (unsigned int)field_40 >> 1 ) & 1 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00684a30
tStream& tControlAsset::vfunction5( tStream& s )
{
	tAsset::vfunction5( s );
	field_60.fn_0067f5d0( s );
	return s;
}

// FUNCTION: STARFLEETOP 0x00684a50
tStream& tControlAsset::vfunction6( tStream& s )
{
	tAsset::vfunction6( s );
	field_60.fn_0067f6e0( s );
	return s;
}

#include "unsorted/tControl.h"

// FUNCTION: STARFLEETOP 0x00684a70
tControl::tControl()
{
	field_e0 &= ~7;
	field_40 |= 8;
	field_70 = 0;
}

// FUNCTION: STARFLEETOP 0x00684bb0
tSpriteCntl::tSpriteCntl()
{
	field_04_0 = 0;
	field_04_1 = 0;
}

// FUNCTION: STARFLEETOP 0x00684c00
c_00684c00::c_00684c00()
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
			field_00[ i ][ j ].field_00_29 = 1;
}

// FUNCTION: STARFLEETOP 0x00684c30
tStream& c_00684c00::fn_00684c30( tStream& s )
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
		{
			unsigned short* p = (unsigned short*)&field_00[ i ][ j ];
			s.fn_slot2( p, 4 );
			if ( s.fSwap )
			{
				unsigned short hi = p[1];
				unsigned short lo = p[0];
				p[0] = (unsigned short)( ( hi >> 8 ) | ( hi << 8 ) );
				p[1] = (unsigned short)( ( lo >> 8 ) | ( lo << 8 ) );
			}
		}
	return s;
}

// FUNCTION: STARFLEETOP 0x00684c90
tStream& c_00684c00::fn_00684c90( tStream& s )
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
			s << *(unsigned long*)&field_00[ i ][ j ];
	return s;
}

// FUNCTION: STARFLEETOP 0x00684cf0
void c_00684c00::fn_00684cf0( const c_00684c00& x )
{
	for ( int i = 0; i < 4; i++ )
		for ( int j = 0; j < 3; j++ )
			if ( field_00[ i ][ j ].fn_IsSet() )
				field_00[ i ][ j ] = x.field_00[ i ][ j ];
}

#include "unsorted/tSurface.h"

// HYPOTHESIS: an inline of the original's: a word without the top bit is an index of eight bits.
static inline unsigned short fn_ElementColor( unsigned int color )
{
	return (unsigned short)( ( color & 0x80000000 ) ? color : ( color & 0xff ) );
}

// FUNCTION: STARFLEETOP 0x00684d30
void c_00684c00::fn_00684d30( tVisStateObject *object, const tRect *area )
{
	tRect rect( object->field_34 );
	tSurface *surface = object->field_14;
	if ( !surface )
		return;

	int state = 0;
	if ( object->vfunction14() )
		state = 2;
	else
	{
		if ( object->vfunction16() || (unsigned char)object->vfunction10() )
			state = 3;
		if ( object->field_68 & 0x10 )
			state = 1;
	}

	tRect r( object->field_34 );
	const unsigned int *colors = (const unsigned int *)field_00[ state ];
	surface->fn_006755b0( fn_ElementColor( colors[ 0 ] ), &rect, area, 1, 0, 0 );
	if ( state == 1 )
	{
		r.right--;
		r.bottom--;
		surface->fn_006757f0( 0, r.right, r.top, r.left, r.top, 1, area );
		surface->fn_006757f0( 0, r.left, r.top, r.left, r.bottom, 1, area );
		r.left++;
		r.top++;
		r.right--;
		r.bottom--;
		unsigned int color = *(const unsigned int *)&field_00[ 1 ][ 1 ];
		surface->fn_006757f0( fn_ElementColor( color ), r.right, r.top, r.left, r.top, 1, area );
		surface->fn_006757f0( fn_ElementColor( color ), r.left, r.top, r.left, r.bottom, 1, area );
		r.right++;
		r.bottom++;
		color = *(const unsigned int *)&field_00[ 1 ][ 2 ];
		surface->fn_006757f0( fn_ElementColor( color ), r.right, r.bottom, r.left, r.bottom, 1, area );
		surface->fn_006757f0( fn_ElementColor( color ), r.right, r.top, r.right, r.bottom, 1, area );
	}
	else
	{
		r.right -= 2;
		r.bottom -= 2;
		unsigned int color = colors[ 1 ];
		surface->fn_006757f0( fn_ElementColor( color ), r.right, r.top, r.left, r.top, 1, area );
		surface->fn_006757f0( fn_ElementColor( color ), r.left, r.top, r.left, r.bottom, 1, area );
		r.left++;
		r.top++;
		color = colors[ 2 ];
		surface->fn_006757f0( fn_ElementColor( color ), r.right, r.bottom, r.left, r.bottom, 1, area );
		surface->fn_006757f0( fn_ElementColor( color ), r.right, r.top, r.right, r.bottom, 1, area );
		r.left--;
		r.top--;
		r.right++;
		r.bottom++;
		surface->fn_006757f0( 0, r.right, r.bottom, r.left, r.bottom, 1, area );
		surface->fn_006757f0( 0, r.right, r.top, r.right, r.bottom, 1, area );
	}
}

// MATCH-ONLY: makes VC6 emit the erase, which is inline as every other unit has it, out of line.
#pragma inline_depth( 0 )
void fn_emit_00684120( fn_00684120_tree& tree, fn_00684120_tree::iterator where ) { tree.erase( where ); }
#pragma inline_depth()
