// Unit:      unsorted/fn_00619000.cpp
// Functions: 0x00619010 to 0x00619bc0, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <stdio.h>
#include <exception>
#include <vector>

#define CryptoPP_Integer_DESTRUCTOR	// MATCH-ONLY: for 0x00619470
#include "unsorted/fn_00612b50_vector.h"
#include "unsorted/fn_00618f70_owner.h"

// HYPOTHESIS: the library's _Construct for a port, named as 0x00612b50 names it.
void fn_00613d90( fn_00612b50_vector::entry* dest, fn_00612b50_vector::entry* src );

// MATCH-ONLY: sends the vector's element copies to that one symbol.
template<> inline void std::allocator< fn_00619a00_owner >::construct( pointer _P, const fn_00619a00_owner& _V )
{
	fn_00613d90( (fn_00612b50_vector::entry*)_P, (fn_00612b50_vector::entry*)&_V );
}
inline void fn_00619750_destroy( fn_00619a00_owner* _F, fn_00619a00_owner* _L ) { for (; _F != _L; ++_F) ( (CryptoPP::Integer*)_F )->fn_00611ea0(); }	// MATCH-ONLY: the insert's _Destroy, by the name 0x00611ea0 is claimed under
// The library's fill insert for a port is defined below, at 0x00619750.
template<> inline void std::vector< fn_00619a00_owner >::insert( iterator _P, size_type _M, const fn_00619a00_owner& _X );

// The element copy construction 0x00613d40 (the library's _Construct), and the library's fill
// (0x00613de0) and copy_backward (0x00613e10).
namespace std
{
template<> void _Construct( CryptoPP::Integer* _P, const CryptoPP::Integer& _V );
template<> void fill( CryptoPP::Integer* _F, CryptoPP::Integer* _L, const CryptoPP::Integer& _X );
template<> CryptoPP::Integer* copy_backward( CryptoPP::Integer* _F, CryptoPP::Integer* _L, CryptoPP::Integer* _X );
};

// Lists the serial ports that can be opened, COM1 to COM4.
// FUNCTION: STARFLEETOP 0x00619080
void fn_00618f70_owner::fn_00619080()
{
	m_70.clear();
	for ( int i = 1; i < 5; i++ )
	{
		char name[12];
		sprintf( name, "COM%d", i );
		HANDLE port = CreateFile( name, GENERIC_READ | GENERIC_WRITE, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0 );
		if ( port != INVALID_HANDLE_VALUE )
		{
			CloseHandle( port );
			fn_00619a00_owner entry;
			entry.m00.f0.fn_0060f810( name );
			entry.m0c = i;
			m_70.push_back( entry );
		}
	}
}

#include "unsorted/fn_00619190_owner.h"
// The class is in the header above; empty lines keep the line numbers.








// FUNCTION: STARFLEETOP 0x00619190
int * fn_00619190_owner::fn_00619190()
{
	return &m_70;
}

#include "unsorted/fn_00616000_Error.h"

// HYPOTHESIS: the kinds of data an address element holds; the values are DirectPlay's.
extern const GUID g_007bb058;	// the serial port
extern const GUID g_007bb0a8;	// the service provider
// HYPOTHESIS: DirectPlay's service provider for the serial connection.
extern const GUID g_007bb0e8;

// Lists the parts of a serial address: the provider, and the port with its settings, which arrive
// as positions in lists.
// FUNCTION: STARFLEETOP 0x006191a0
void fn_00618f70_owner::fn_006191a0( const fn_00619a00_owner* pPort, int baudRate, int parity, int stopBits, int flowControl )
{
	m_80.f0 = pPort->m0c;

	switch ( baudRate )
	{
	case 0:
		m_80.f4 = CBR_110;
		break;
	case 1:
		m_80.f4 = CBR_300;
		break;
	case 2:
		m_80.f4 = CBR_600;
		break;
	case 3:
		m_80.f4 = CBR_1200;
		break;
	case 4:
		m_80.f4 = CBR_2400;
		break;
	case 5:
		m_80.f4 = CBR_4800;
		break;
	case 6:
		m_80.f4 = CBR_9600;
		break;
	case 7:
		m_80.f4 = CBR_14400;
		break;
	case 8:
		m_80.f4 = CBR_19200;
		break;
	case 9:
		m_80.f4 = CBR_38400;
		break;
	case 10:
		m_80.f4 = CBR_56000;
		break;
	case 11:
		m_80.f4 = CBR_57600;
		break;
	case 12:
		m_80.f4 = CBR_115200;
		break;
	case 13:
		m_80.f4 = CBR_128000;
		break;
	case 14:
		m_80.f4 = CBR_256000;
		break;
	}

	switch ( stopBits )
	{
	case 0:
		m_80.f8 = ONESTOPBIT;
		break;
	case 1:
		m_80.f8 = ONE5STOPBITS;
		break;
	case 2:
		m_80.f8 = TWOSTOPBITS;
		break;
	}

	switch ( parity )
	{
	case 0:
		m_80.fC = NOPARITY;
		break;
	case 1:
		m_80.fC = EVENPARITY;
		break;
	case 2:
		m_80.fC = ODDPARITY;
		break;
	case 3:
		m_80.fC = MARKPARITY;
		break;
	}

	switch ( flowControl )
	{
	case 0:
		m_80.f10 = 0;
		break;
	case 1:
		m_80.f10 = 1;
		break;
	case 2:
		m_80.f10 = 2;
		break;
	case 3:
		m_80.f10 = 3;
		break;
	case 4:
		m_80.f10 = 4;
		break;
	}

	m_24 = 0;

	m_28[m_24].f0 = g_007bb0a8;
	m_28[m_24].f10 = sizeof( GUID );
	m_28[m_24].f14 = &g_007bb0e8;
	m_24++;

	m_28[m_24].f0 = g_007bb058;
	m_28[m_24].f10 = sizeof( m_80 );
	m_28[m_24].f14 = &m_80;
	m_24++;

	if ( m_24 > 3 )
		throw fn_00616000_Error( "Too many address elements", fn_00619a20_Context() );
	m_18 = 0;
}

// MATCH-ONLY: the library's fill and copy_backward under names of their own: 0x00619470 expands them,
// where 0x0061a2c0 calls the copies declared above.
inline void fn_00619470_fill( CryptoPP::Integer* _F, CryptoPP::Integer* _L, const CryptoPP::Integer& _X )
{
	for (; _F != _L; ++_F)
		*_F = _X;
}

inline CryptoPP::Integer* fn_00619470_copy_backward( CryptoPP::Integer* _F, CryptoPP::Integer* _L, CryptoPP::Integer* _X )
{
	while (_F != _L)
		*--_X = *--_L;
	return _X;
}

// MATCH-ONLY: the library's insert( iterator, size_type, const T& ) for CryptoPP::Integer, written
// as a specialization so that this unit emits it; its caller is in unsorted/fn_00618940.cpp.
// FUNCTION: STARFLEETOP 0x00619470
template<> void std::vector< CryptoPP::Integer >::insert( iterator _P, size_type _M, const CryptoPP::Integer& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		_Destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fn_00619470_fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		fn_00619470_copy_backward( _P, _Last - _M, _Last );
		fn_00619470_fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// MATCH-ONLY: never called; the specialization of 0x00619470 is inline, and this makes VC6 emit it.
void fn_emit_00619470( std::vector< CryptoPP::Integer >* v, const CryptoPP::Integer& value )
{
	void (std::vector< CryptoPP::Integer >::*insert)( CryptoPP::Integer*, unsigned int, const CryptoPP::Integer& ) = &std::vector< CryptoPP::Integer >::insert;
	(v->*insert)( v->end(), 1, value );
}

// MATCH-ONLY: the library's insert( iterator, size_type, const T& ) for a port, written as a
// specialization so that the copy's body has source lines in this unit; inline, so that VC6 compiles
// it at the end, as an instance, where it can expand the assignment 0x00619a00.
// FUNCTION: STARFLEETOP 0x00619750
template<> inline void std::vector< fn_00619a00_owner >::insert( iterator _P, size_type _M, const fn_00619a00_owner& _X )
{
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void *)0 );
		iterator _Q = _Ucopy( _First, _P, _S );
		_Ufill( _Q, _M, _X );
		_Ucopy( _P, _Last, _Q + _M );
		fn_00619750_destroy( _First, _Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		_Ucopy( _P, _Last, _P + _M );
		_Ufill( _Last, _M - ( _Last - _P ), _X );
		fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		copy_backward( _P, _Last - _M, _Last );
		fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// HYPOTHESIS: 0x0060f790 is Integer::operator= (library lead); only its 12-byte size is known.
#include "unsorted/Integer.h"
#include "unsorted/fn_00619a00_owner.h"

// FUNCTION: STARFLEETOP 0x00619a00
inline fn_00619a00_owner &fn_00619a00_owner::operator=( const fn_00619a00_owner &other )
{
	m00 = other.m00;
	m0c = other.m0c;
	return *this;
}

// HYPOTHESIS: the context argument of the thrown types; declared in unsorted/fn_00616000.cpp.
class fn_00619a20_Context;

#include "unsorted/fn_00619af0_owner.h"
// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x00619a20
fn_00619a20_Context::fn_00619a20_Context() throw()
{
	fA = 0;
	fB = 0;
	fC = 0;
	fD = 0;
}

// FUNCTION: STARFLEETOP 0x00619a50
fn_00619af0_owner::fn_00619af0_owner( const char* pName, const fn_00619a20_Context& context )
	: exception( pName ), fn_00619a20_Context( context )
{
	if ( context.fD )
	{
		OutputDebugString( pName );
		OutputDebugString( "\n" );
	}
}

// FUNCTION: STARFLEETOP 0x00619ab0
fn_00619af0_owner::fn_00619af0_owner( const fn_00619af0_owner& other )
	: exception( other )
{
	// MATCH-ONLY: through the first field; a conversion to the base adds a null test.
	fn_00619a20_Context::operator=( *(const fn_00619a20_Context*)&other.fA );
}

// FUNCTION: STARFLEETOP 0x00619af0
fn_00619af0_owner::~fn_00619af0_owner()
{
}

#include "unsorted/fn_00616000_Error.h"

// FUNCTION: STARFLEETOP 0x00619b10
fn_00616000_Error::fn_00616000_Error( const char* pName, const fn_00619a20_Context& context )
	: fn_00619af0_owner( pName, context )
{
}

#include "unsorted/fn_00619b50_Error.h"
// The classes are in the header above; empty lines keep the line numbers.





// FUNCTION: STARFLEETOP 0x00619b30
fn_00619b30_Error::fn_00619b30_Error( const char* pName, const fn_00619a20_Context& context )
	: fn_00619af0_owner( pName, context )
{
}








// FUNCTION: STARFLEETOP 0x00619b50
fn_00619b50_Error::fn_00619b50_Error( const char* pName, const fn_00619a20_Context& context )
	: fn_00619b30_Error( pName, context )
{
}

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose destructor is empty (0x004bd431); neither
// the global nor its class is identified.
// FUNCTION: STARFLEETOP 0x00619bb0
void fn_00619bb0()
{
	atexit( fn_004bd431 );
}

#include "unsorted/fn_00613f80_Target.h"

class tCoopThread;

// DirectPlay's session callback: adds each session it reports to the caller's list.
// FUNCTION: STARFLEETOP 0x00619bc0
int __stdcall fn_00619bc0( const void* pDesc, unsigned long* pTimeout, unsigned long flags, void* pContext )
{
	if ( flags & 1 )
		return 0;
	// MATCH-ONLY: the cast names the vector's folded members (0x00675000, 0x0068eda0) by the element
	// type the symbol table knows them under.
	( (std::vector< tCoopThread* >*)pContext )->push_back( (tCoopThread*)new fn_00613f80_Target( (void*)pDesc ) );
	return 1;
}

#include "unsorted/fn_006166c0_Name.h"
#include "unsorted/fn_00616000_DirectPlayObject.h"
#include "unsorted/fn_00616700_Entry.h"
#include "unsorted/fn_00616700_Provider.h"
#include "unsorted/fn_006724f0_pair.h"
#include "unsorted/fn_00618840_owner.h"
#include "unsorted/fn_00618950_owner.h"

// HYPOTHESIS: DirectPlay's service providers; 0x00619dc0 gives each its name.
extern const GUID g_007bb0d8;	// "Modem"
extern const GUID g_007bb0f8;	// "IP"
extern const GUID g_007bb108;	// "IPX"
extern const GUID g_007b6650;	// "DPSim"
extern const GUID g_007b6660;	// "MPlayer"
// HYPOTHESIS: the class id and interface id of the DirectPlay object.
extern const GUID g_007bb118;
extern const GUID g_007bb128;

// MATCH-ONLY: the library's _Insert (0x00613920) and the iterator's _Dec (0x006d40d0), which the
// original shares between its trees, declared as specializations, so that VC6 calls them and emits
// no copy of them.
typedef std::map<long, long>::_Imp fn_00619dc0_tree;
template<> fn_00619dc0_tree::iterator fn_00619dc0_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
typedef std::map<char, long>::_Imp fn_00619dc0_decTree;
template<> void fn_00619dc0_decTree::iterator::_Dec();

class fn_00619dc0_map : public fn_00619dc0_tree
{
public:
	typedef std::map<long, long>::_Kfn	_Kfn;
	// MATCH-ONLY: the library's insert(_V), which the original expanded here, with _Dec and the
	// pair's constructor by their shared names. The last pair's constructor is a call, the others
	// are expanded, as in the original.
	__forceinline fn_006724f0_pair	insert( const value_type& _V )
	{
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		bool _Ans = true;
		while ( _X != _Nil )
		{
			_Y = _X;
			_Ans = key_compare( _Kfn()( _V ), _Key( _X ) );
			_X = _Ans ? _Left( _X ) : _Right( _X );
		}
		if ( _Multi )
			return fn_006724f0_pair( shared( _Insert( _X, _Y, _V ) ), true, fn_006724f0_inline );
		iterator _P = iterator( _Y );
		if ( !_Ans )
			;
		else if ( _P == begin() )
			return fn_006724f0_pair( shared( _Insert( _X, _Y, _V ) ), true, fn_006724f0_inline );
		else
			( (fn_00619dc0_decTree::iterator *)&_P )->_Dec();
		if ( key_compare( _Key( _P._Mynode() ), _Kfn()( _V ) ) )
			return fn_006724f0_pair( shared( _Insert( _X, _Y, _V ) ), true, fn_006724f0_inline );
		return fn_006724f0_pair( shared( _P ), false );
	}
	// MATCH-ONLY: map's operator[].
	__forceinline long&	operator[]( const long& key )
	{
		fn_006dc5c0_tree::iterator it = insert( value_type( key, long() ) ).first;
		return ( **(iterator *)&it ).second;
	}

private:
	static const fn_006dc5c0_tree::iterator&	shared( const iterator& _P ) { return (const fn_006dc5c0_tree::iterator&)_P; }
};

// DirectPlay's connection callback: tries the connection, and adds an entry with its name and its
// provider object to the caller's map, under the number of its kind.
// FUNCTION: STARFLEETOP 0x00619dc0
int __stdcall fn_00619dc0( const GUID* pId, void* pConnection, unsigned long size, const void* pName, unsigned long flags, void* pContext )
{
	if ( pContext == 0 )
		return 0;

	bool isAvailable = true;
	fn_00616000_DirectPlayObject* pDirectPlay;
	long hr = CoCreateInstance( g_007bb118, 0, CLSCTX_ALL, g_007bb128, (void**)&pDirectPlay );
	if ( hr < 0 )
		return 0;
	hr = pDirectPlay->InitializeConnection( pConnection, 0 );
	if ( hr < 0 )
		isAvailable = false;
	pDirectPlay->Release();

	fn_00616700_Entry* pEntry = new fn_00616700_Entry;
	pEntry->fC.fn_0060f810( ( (const fn_006166c0_Name*)pName )->fShortName );
	const fn_00618850_elem* pElem = (const fn_00618850_elem*)pId;
	if ( *pId == g_007bb0f8 )
	{
		pEntry->f18 = 1;
		pEntry->f0.fn_0060f810( "IP" );
		pEntry->fProvider = (fn_00616700_Provider*)new fn_00618950_owner( pElem, size, pConnection );
	}
	else if ( *pId == g_007bb108 )
	{
		pEntry->f18 = 2;
		pEntry->f0.fn_0060f810( "IPX" );
		pEntry->fProvider = (fn_00616700_Provider*)new fn_00618af0_owner( pElem, size, pConnection );
	}
	else if ( *pId == g_007bb0d8 )
	{
		pEntry->f18 = 3;
		pEntry->f0.fn_0060f810( "Modem" );
		pEntry->fProvider = new fn_00616700_Provider( pElem, size, pConnection );
	}
	else if ( *pId == g_007bb0e8 )
	{
		pEntry->f18 = 4;
		pEntry->f0.fn_0060f810( "Serial" );
		pEntry->fProvider = (fn_00616700_Provider*)new fn_00618f70_owner( pElem, size, pConnection );
	}
	else if ( *pId == g_007b6650 )
	{
		pEntry->f18 = 6;
		pEntry->f0.fn_0060f810( "DPSim" );
		pEntry->fProvider = (fn_00616700_Provider*)new fn_00618950_owner( pElem, size, pConnection );
	}
	else if ( *pId == g_007b6660 )
	{
		pEntry->f18 = 7;
		pEntry->f0.fn_0060f810( "MPlayer" );
		pEntry->fProvider = (fn_00616700_Provider*)new fn_00618950_owner( pElem, size, pConnection );
	}
	( (fn_00618840_owner*)pEntry )->fn_00618840( isAvailable );
	if ( pEntry->f18 != 0 )
		( *(fn_00619dc0_map*)pContext )[ pEntry->f18 ] = (long)pEntry;
	return 1;
}

#include "unsorted/fn_006141b0_class.h"
#include "unsorted/fn_00614270_owner.h"
#include "unsorted/fn_0061b7f0_tree.h"

// HYPOTHESIS: the caller's map of the records 0x0061a180 makes, by their ids.
// MATCH-ONLY: map's operator[], written on the insert the original calls (0x0061b7f0).
template< class T > class fn_0061a180_map : public std::map<long, T*>::_Imp
{
public:
	__forceinline fn_0061b7f0_tree::_Pairib	insertValue( const value_type& value )
	{
		return ( (fn_0061b7f0_tree *)this )->insert( *(const fn_0061b7f0_tree::value_type *)&value );
	}
	__forceinline T*&	operator[]( const long& key )
	{
		fn_0061b7f0_tree::iterator it = insertValue( value_type( key, (T *)0 ) ).first;
		return ( **(iterator *)&it ).second;
	}
};

// DirectPlay's callback for players (type 1) and groups (type 0): adds a record with the id and
// the two names to the caller's map.
// FUNCTION: STARFLEETOP 0x0061a180
int __stdcall fn_0061a180( unsigned long player, unsigned long type, const void* pName, unsigned long flags, void* pContext )
{
	const fn_006166c0_Name* name = (const fn_006166c0_Name*)pName;
	if ( type == 1 )
	{
		fn_006141b0_class* pPlayer = new fn_006141b0_class;
		pPlayer->m00 = player;
		pPlayer->m04.fn_0060f810( name->fShortName );
		pPlayer->m10.fn_0060f810( name->fLongName );
		( *(fn_0061a180_map< fn_006141b0_class >*)pContext )[ player ] = pPlayer;
	}
	else if ( type == 0 )
	{
		fn_00614270_owner* pGroup = new fn_00614270_owner;
		pGroup->field_00 = player;
		pGroup->field_04.fn_0060f810( name->fShortName );
		pGroup->field_10.fn_0060f810( name->fLongName );
		( *(fn_0061a180_map< fn_00614270_owner >*)pContext )[ player ] = pGroup;
	}
	return 1;
}

#include "unsorted/fn_00612bb0_vector.h"
#include "unsorted/fn_00612be0_vector.h"
#include "unsorted/tMapTerrain.h"

// HYPOTHESIS: the kind of an address element that holds the modems' names; the value is DirectPlay's.
extern const GUID g_007bb088;

void fn_00613e50( fn_0060f640_str* _P, const fn_0060f640_str& _V );
// MATCH-ONLY: the shared _Ufill (0x006138f0). The whole class is specialized, with this member
// declared only: with the library's own body in sight, VC6 expands it.
namespace std
{
template<> class vector< tMapTerrain, allocator< tMapTerrain > >
{
protected:
	void	_Ufill( tMapTerrain* _F, unsigned int _N, const tMapTerrain& _X );
};
}

// MATCH-ONLY: that member is protected, hence the class.
typedef std::vector< tMapTerrain > fn_0061a2c0_terrains;
class fn_0061a2c0_fill : public fn_0061a2c0_terrains
{
public:
	using fn_0061a2c0_terrains::_Ufill;
};

// HYPOTHESIS: the library's vector of the string class at 0x0060f640, as far as push_back needs it.
// MATCH-ONLY: written out so that its members are called by the names their addresses have, and
// directly: through an inline member of this class VC6 evaluates their arguments in another order.
class fn_0061a2c0_vector
{
public:
	typedef fn_0060f640_str*	iterator;
	typedef fn_00612be0_vector::entry*	entry;
	typedef CryptoPP::Integer*	integer;

	unsigned int	size() const { return _First == 0 ? 0 : _Last - _First; }
	iterator	end() { return _Last; }
	__forceinline void	push_back( const fn_0060f640_str& _X ) { insert( end(), 1, _X ); }
	__forceinline void	insert( iterator _P, unsigned int _M, const fn_0060f640_str& _X )
	{
		if ( _End - _Last < _M )
		{
			unsigned int _N = size() + ( _M < size() ? size() : _M );
			iterator _S = allocator.allocate( _N, (void *)0 );
			iterator _Q = _S;
			for ( iterator _F = _First; _F != _P; ++_Q, ++_F )
				fn_00613e50( _Q, *_F );
			( (fn_0061a2c0_fill*)this )->_Ufill( (tMapTerrain*)_Q, _M, (const tMapTerrain&)_X );
			( (fn_00612be0_vector*)this )->fn_00612be0( (entry)_P, (entry)_Last, (entry)( _Q + _M ) );
			( (fn_00612bb0_vector*)this )->fn_00612bb0( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_End = _S + _N;
			_Last = _S + size() + _M;
			_First = _S;
		}
		else if ( _Last - _P < _M )
		{
			( (fn_00612be0_vector*)this )->fn_00612be0( (entry)_P, (entry)_Last, (entry)( _P + _M ) );
			( (fn_0061a2c0_fill*)this )->_Ufill( (tMapTerrain*)_Last, _M - ( _Last - _P ), (const tMapTerrain&)_X );
			std::fill( (integer)_P, (integer)_Last, (const CryptoPP::Integer&)_X );
			_Last += _M;
		}
		else if ( 0 < _M )
		{
			( (fn_00612be0_vector*)this )->fn_00612be0( (entry)( _Last - _M ), (entry)_Last, (entry)_Last );
			std::copy_backward( (integer)_P, (integer)( _Last - _M ), (integer)_Last );
			std::fill( (integer)_P, (integer)( _P + _M ), (const CryptoPP::Integer&)_X );
			_Last += _M;
		}
	}

private:
	std::allocator<fn_0060f640_str>	allocator;
	iterator	_First, _Last, _End;
};

// DirectPlay's address callback: the data is a list of strings, one after the other, that ends with
// an empty one; adds each to the caller's list.
// FUNCTION: STARFLEETOP 0x0061a2c0
int __stdcall fn_0061a2c0( const GUID& guid, unsigned long size, const void* pData, void* pContext )
{
	fn_0061a2c0_vector* pStrings = (fn_0061a2c0_vector*)pContext;
	if ( pStrings == 0 )
		return 0;
	const char* text = (const char*)pData;
	if ( guid == g_007bb088 )
	{
		for ( ; strlen( text ); text += strlen( text ) + 1 )
		{
			fn_0060f640_str string( text );
			pStrings->push_back( string );
		}
	}
	return 1;
}
