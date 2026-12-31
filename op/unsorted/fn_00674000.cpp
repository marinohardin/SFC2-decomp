// Unit:      unsorted/fn_00674000.cpp
// Functions: 0x00674070 to 0x00674d90, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <map>
#include <vector>
#define C_00C690D0_OBJECT_FN_00674800 1
#define TMAINSTAGE_FN_00674A00 1
#define TMAINSTAGE_FN_006749F0
#define C_00C690D0_OBJECT_FN_00674270 1
#include "unsorted/c_00692f60_Error.h"
#include "unsorted/c_00c690d0_Object.h"
#include "unsorted/fn_00685ac0_owner.h"
#include "unsorted/tListBox_Base.h"	// g_00c69100
#include "unsorted/tAsset.h"
#include "unsorted/tVisGroup.h"
#include "unsorted/fn_00674980_Owner.h"
#include "unsorted/tUIStage.h"
#include "unsorted/tConnector.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tSurface.h"
#include "unsorted/tFader.h"
#include "Tiger/tsay.h"

extern tSay g_00c693a0;
extern unsigned char g_00c69414;	// HYPOTHESIS: set, it silences the warnings
// MATCH-ONLY: an empty debug print, folded with LogThreadEvent (0x006c9980).
void LogThreadEvent( char*, long ); typedef void (*fn_006c9980_Message)( const char *message, ... );

tVisObject *fn_00683dd0( const char *name );	// HYPOTHESIS: makes the object of a class name
int fn_00675ec0( const tString &name );	// HYPOTHESIS: the asset id of a name
tVisObject *fn_00685320( int kind, int id );	// HYPOTHESIS: makes the object of an asset's kind

inline tVisObject *c_00c690d0_Object::fn_00674840( int id, c_00c690d0_Object *parent, int a, int b, int c )
{
	return ( (tMainStage *)this )->fn_00674840( id, (tVisGroup *)parent, a, b, c );
}

// HYPOTHESIS: a string with a word beside it; its copy constructor is all that is known.
struct fn_00674070_Entry
{
	fn_00674070_Entry( const fn_00674070_Entry &other );

	tString field_00;
	short field_28;
};

// FUNCTION: STARFLEETOP 0x00674070
fn_00674070_Entry::fn_00674070_Entry( const fn_00674070_Entry &other )
	: field_00( other.field_00 ), field_28( other.field_28 )
{
}

// FUNCTION: STARFLEETOP 0x00674090
void c_00c690d0_Strings::fn_00674090()
{
	tString name( "uq3.txt" );
	fn_00673b20( name, 0 );
}

// FUNCTION: STARFLEETOP 0x006740f0
const tString &c_00c690d0_Strings::fn_006740f0( int id )
{
	static tString sEmpty( g_0083b344 );
	if ( (unsigned int)id > 0 && (unsigned int)id <= m4b4.size() )
		return *m4b4[ id - 1 ];
	return sEmpty;
}

// HYPOTHESIS: the map at +0x4a0 of the object at 0x00c690d0, ids by name; written int as in the
// symbol of the _Lbound (0x00684790) the original shares between its maps.
typedef std::map<tString, int, less_ss> fn_00674170_map;

// MATCH-ONLY: declared as a specialization, so that VC6 calls it and emits no copy of it.
template<> fn_00674170_map::_Imp::_Nodeptr fn_00674170_map::_Imp::_Lbound( const tString& _Kv ) const;

// FUNCTION: STARFLEETOP 0x00674170
int fn_00674170( const tString &name )
{
	if ( g_00c690d0 )
	{
		fn_00674170_map::iterator it = ( (fn_00674170_map *)( g_00c690d0->pad_000 + 0x4a0 ) )->find( name );
		if ( it != ( (fn_00674170_map *)( g_00c690d0->pad_000 + 0x4a0 ) )->end() )
			return (*it).second;
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x006741e0
int fn_006741e0( const char *name )
{
	tString text( name );
	return fn_00674170( text );
}

// FUNCTION: STARFLEETOP 0x00674250
void c_00c690d0_Object::fn_00674250( int id )
{
	tVisGroup *group = fn_00674780( id );
	if ( group )
		group->vfunction40();
}

void fn_00674fe0( int a, int b );	// HYPOTHESIS: what the fader calls when the dissolve is over

// HYPOTHESIS: grows a rectangle to cover another one; the original expands it twice.
static inline void fn_00674270_Cover( tRect &rect, const tRect *pR )
{
	if ( pR->left < rect.left )		rect.left	= pR->left;
	if ( pR->top < rect.top )		rect.top	= pR->top;
	if ( pR->right > rect.right )	rect.right	= pR->right;
	if ( pR->bottom > rect.bottom )	rect.bottom	= pR->bottom;
}

// HYPOTHESIS: an inline accessor of the surface's byte at +0x74: the original keeps the value in a
// temporary of its own.
static inline unsigned char fn_00674270_Field74( const tSurface *surface )
{
	return surface->field_74;
}

// HYPOTHESIS: an inline member of the surface that sets its position.
static inline void fn_00674270_SetPosition( tSurface *surface, short x, short y )
{
	surface->field_6C.x = x;
	surface->field_6C.y = y;
}

// FUNCTION: STARFLEETOP 0x00674270
int c_00c690d0_Object::fn_00674270( const std::vector< tVisObject * > &out, const std::vector< int > &in, int mode, unsigned int count, int c, int d, void (*callback)( int, int ), int e, int value )
{
	if ( !out.size() && !in.size() )
		return 1;

	if ( !field_480 && !field_484 )
	{
		tSurface *surface = ( (tObjBase *)this )->field_14;
		( (tMainStage *)this )->vfunction44( 0 );

		tRect rect( 0x7ffd, 0x7ffd, -0x7ffd, -0x7ffd );
		if ( out.size() )
		{
			for ( std::vector< tVisObject * >::const_iterator it = out.begin(); it != out.end(); ++it )
			{
				fn_00674270_Cover( rect, &(*it)->field_34 );
				( (tMainStage *)this )->fn_006749f0( *it );
			}
		}
		if ( in.size() )
		{
			for ( std::vector< int >::const_iterator it = in.begin(); it != in.end(); ++it )
			{
				tVisGroup *group = fn_00674780( *it );
				if ( group )
					fn_00674270_Cover( rect, &group->field_34 );
			}
		}
		if ( rect.left < 0 )		rect.left	= 0;
		if ( rect.top < 0 )			rect.top	= 0;
		if ( rect.right > 640 )		rect.right	= 640;
		if ( rect.bottom > 480 )	rect.bottom	= 480;

		field_484 = new tSurface( 0, 0, rect.mWidth() * 2, rect.mHeight(), rect.mWidth() * 2, 0, fn_00674270_Field74( ( (tObjBase *)this )->field_14 ) );
		fn_00674270_SetPosition( (tSurface *)field_484, rect.left, rect.top );
		( (tObjBase *)this )->fn_0067d4a0( (tSurface *)field_484 );
		if ( in.size() )
		{
			for ( std::vector< int >::const_iterator it = in.begin(); it != in.end(); ++it )
				fn_00674250( *it );
		}
		( (tObjBase *)this )->vfunction8( &rect );
		( (tObjBase *)this )->fn_0067d4a0( surface );

		field_52C = callback;
		field_530 = value;
		field_480 = new tFader;
		field_480->field_48 = 0x26fb;
		( (tFader *)field_480 )->dc_SetPicture( (unsigned short *)( (tSurface *)field_484 )->field_60, rect.mWidth(), rect.mHeight() );
		( (tFader *)field_480 )->dc_SetBucketSize( count );
		( (tFader *)field_480 )->dc_SetPixelsPerStep( c );
		( (tFader *)field_480 )->dc_SetDissolveTime( d );
		( (tFader *)field_480 )->dc_SetPicturePosition( rect.left, rect.top );
		field_47C = 1;
		( (tObjBase *)this )->vfunction5( field_480 );
		( (tFader *)field_480 )->dc_StartDissolveWithCallback( fn_00674fe0, 0, e, mode );
		return 0;
	}

	if ( out.size() )
	{
		for ( std::vector< tVisObject * >::const_iterator it = out.begin(); it != out.end(); ++it )
			( (tMainStage *)this )->fn_006749f0( *it );
	}
	if ( in.size() )
	{
		for ( std::vector< int >::const_iterator it = in.begin(); it != in.end(); ++it )
			fn_00674250( *it );
	}
	if ( !g_00c69414 )
	{
		const char *message = "Fader already in operation, cannnot use twice!\n";
		( (fn_006c9980_Message)LogThreadEvent )( message );
		g_00c693a0.mSay( message );
	}
	return 2;
}

// FUNCTION: STARFLEETOP 0x006746d0
void c_00c690d0_Object::fn_006746d0( int a, int b )
{
	field_47C = 0;
	if ( field_480 )
	{
		tObjBase *object = field_480;
		field_480 = 0;
		( (tObjBase *)this )->vfunction6( object, true );
		delete object;
	}
	if ( field_484 )
	{
		delete field_484;
		field_484 = 0;
	}
	if ( field_52C )
	{
		void (*callback)( int, int ) = field_52C;
		int value = field_530;
		field_52C = 0;
		field_530 = 0;
		callback( b, value );
	}
}

// FUNCTION: STARFLEETOP 0x00674750
tObjBase *c_00c690d0_Object::fn_00674750( int id )
{
	tObjBase *found = 0;
	if ( id == 0 )
		return 0;
	for ( tVisObject *child = ( (tObjBase *)this )->field_24; child && !found; child = child->field_04 )
		found = ( (fn_00685ac0_owner *)child )->fn_00685ac0( id );
	return found;
}

// FUNCTION: STARFLEETOP 0x00674780
tVisGroup *c_00c690d0_Object::fn_00674780( int id )
{
	if ( id )
	{
		tObjBase *found = fn_00674750( id );
		if ( found )
			return dynamic_cast< tVisGroup * >( (tVisObject *)found );
		c_00677060_Result *asset = g_00c69100.fn_00677060( id );
		if ( asset && ( (tAsset *)asset )->fn_00675bf0() )
		{
			tVisObject *made = fn_00674840( id, this, 0, 0, -1 );
			return dynamic_cast< tVisGroup * >( made );
		}
	}
	return 0;
}

// FUNCTION: STARFLEETOP 0x00674800
tVisObject *c_00c690d0_Object::fn_00674800( int id, c_00c690d0_Object *parent )
{
	if ( id == 0 )
		return 0;
	tVisObject *found = (tVisObject *)fn_00674750( id );
	if ( !found )
		found = fn_00674840( id, parent, 0, 0, -1 );
	return found;
}

// FUNCTION: STARFLEETOP 0x00674840
tVisObject* tMainStage::fn_00674840( int id, tVisGroup* group, int x, int y, int arg5 )
{
	if ( !id )
		return 0;
	tAsset *asset = (tAsset *)g_00c69100.fn_00677060( id );
	tVisObject *object = vfunction49( id );
	if ( !object )
		object = vfunction50( id );
	if ( !object && asset )
	{
		if ( asset->field_32.mStrLen() )
		{
			object = fn_00683dd0( asset->field_32.mCharStr() );
			if ( !object && !g_00c69414 )
			{
				const char *message = "should have created object for '%s'\n";
				( (fn_006c9980_Message)LogThreadEvent )( message, asset->field_32.mCharStr() );
				g_00c693a0.mSay( message, asset->field_32.mCharStr() );
			}
		}
		if ( !object )
			object = fn_00685320( (unsigned short)asset->field_30, id );
	}
	if ( object )
	{
		bool add = true;
		object->field_44 = arg5;
		if ( group && dynamic_cast< tVisGroup * >( object ) )
		{
			group->vfunction5( object );
			add = false;
		}
		if ( asset )
			( (tVisGroup *)object )->vfunction37( asset );
		object->fn_0067cd70( x, y );
		if ( group && add )
			group->vfunction5( object );
	}
	return object;
}

// FUNCTION: STARFLEETOP 0x00674980
void fn_00674980_Owner::fn_00674980( tObjBase *object )
{
	( (tMainStage *)this )->m488 = true;
	( (tMainStage *)this )->m4c4.vfunction5( object );
}

// FUNCTION: STARFLEETOP 0x006749a0
void tMainStage::fn_006749a0( long arg1 )
{
	tVisObject *keep = (tVisObject *)arg1;
	while ( keep && keep->field_0C != (tVisObject *)this )
		keep = keep->field_0C;
	tVisObject *next;
	for ( tVisObject *child = field_24; child; child = next )
	{
		next = child->field_04;
		if ( child != keep && (int)child != field_480 )
			child->fn_0067cee0();
	}
}

// A member that does not use this: 0x00674270 loads its own this into ecx for both calls.
// FUNCTION: STARFLEETOP 0x006749f0
void tMainStage::fn_006749f0( tObjBase *object )
{
	if ( object )
		object->fn_0067cee0();
}

// FUNCTION: STARFLEETOP 0x00674a00
void tMainStage::fn_00674a00( tVisObject *object )
{
	if ( object == (tVisObject *)this )
	{
		fn_006749a0( 0 );
		return;
	}
	tVisObject *next;
	for ( tVisObject *child = object->field_24; child; child = next )
	{
		next = child->field_04;
		child->fn_0067cee0();
	}
}

// HYPOTHESIS: the tree at +0x48c of the stage: the notifiees that wait for the object of an id. The
// constructor (0x004d3b9f) sets its multi flag, and the key is compared unsigned.
typedef std::multimap< unsigned int, tNotifiee * > fn_00674a30_map;
template<> fn_00674a30_map::_Imp::iterator fn_00674a30_map::_Imp::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
typedef std::map< char, long > fn_006d40d0_map;

// The original shares the iterator's _Dec (0x006d40d0) between the trees with 8-byte values.
// MATCH-ONLY: it is called by the name the symbol table has, and this unit emits no copy of it.
template<> void fn_006d40d0_map::_Imp::iterator::_Dec();
template<> inline void fn_00674a30_map::_Imp::iterator::_Dec()
{
	( (fn_006d40d0_map::_Imp::iterator *)this )->_Dec();
}

// HYPOTHESIS: 99.92%; the instructions are the original's, only the name of _Insert (0x00674d90)
// differs. The symbol table names it for the map of nDataStore::tStreamable::tObjectIDInfo, whose
// values are 24 bytes; this tree's are 8, as its _Dec (0x006d40d0, colour at +0x14) shows.
// FUNCTION: STARFLEETOP 0x00674a30
void tMainStage::fn_00674a30( class tNotifiee *notifiee, int id, tString &name )
{
	tVisObject *object = (tVisObject *)( (c_00c690d0_Object *)this )->fn_00674750( id );
	if ( object )
	{
		tConnector *connector = dynamic_cast< tConnector * >( object );
		if ( connector )
		{
			connector->fn_00671820( notifiee, name );
			return;
		}
		tNotifier *notifier = dynamic_cast< tNotifier * >( object );
		if ( notifier )
		{
			notifier->fn_00671300( notifiee );
			return;
		}
		c_00677060_Result *asset = g_00c69100.fn_00677060( id );
		if ( asset && asset->field_08.mStrLen() )
		{
			if ( !g_00c69414 )
			{
				const char *message = "Found object '%s' but it wasnt connectable\n";
				( (fn_006c9980_Message)LogThreadEvent )( message, asset->field_08.mCharStr() );
				g_00c693a0.mSay( message, asset->field_08.mCharStr() );
			}
		}
		else if ( !g_00c69414 )
		{
			const char *message = "Found object id %d but it wasnt connectable\n";
			( (fn_006c9980_Message)LogThreadEvent )( message, id );
			g_00c693a0.mSay( message, id );
		}
	}
	else
		( (fn_00674a30_map *)&m48c )->insert( fn_00674a30_map::value_type( id, notifiee ) );
}

// HYPOTHESIS: connects a notifiee to the object a name gives; what follows the first '.' names the
// part of the object to connect to.
// FUNCTION: STARFLEETOP 0x00674c20
bool fn_00674c20( tNotifiee *aNotifiee, const char *aName )
{
	tString part;
	tString name( aName );
	unsigned int dot = name.find( '.' );
	if ( dot < (unsigned int)name.mStrLen() )
	{
		part = name.substr( dot + 1 );
		name = name.substr( 0, dot );
	}
	int id = fn_00675ec0( name );
	if ( id )
	{
		if ( g_00c690d0 )
			( (tMainStage *)g_00c690d0 )->fn_00674a30( aNotifiee, id, part );
		return true;
	}
	return false;
}

// The library's _Insert (<xtree>) for the tree of the waiting notifiees; the linker shares it with
// other trees of 8-byte values (0x0061b7f0 calls it).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as for 0x005fb1c2;
// _Construct (0x00692790), which the original calls, has the name of the map of two longs.
namespace std {
template<> void _Construct( pair<const long, long>* _P, const pair<const long, long>& _V );
}
// FUNCTION: STARFLEETOP 0x00674d90
template<> fn_00674a30_map::_Imp::iterator fn_00674a30_map::_Imp::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V )
{
	_Nodeptr _Z = _Buynode( _Y, _Red );
	_Left( _Z ) = _Nil, _Right( _Z ) = _Nil;
	std::_Construct( (std::pair<const long, long> *)&_Value( _Z ), *(const std::pair<const long, long> *)&_V );
	++_Size;
	if ( _Y == _Head || _X != _Nil || key_compare( _V.first, _Key( _Y ) ) )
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
	return iterator( _Z );
}

// The callback the dissolve above is given.
// FUNCTION: STARFLEETOP 0x00674fe0
void fn_00674fe0( int a, int b )
{
	if ( g_00c690d0 )
		( (c_00c690d0_Object *)g_00c690d0 )->fn_006746d0( a, b );
}
