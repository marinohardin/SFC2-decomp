// Unit:      unsorted/fn_00720000.cpp
// Functions: 0x00720b30 to 0x00720fd0, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define XSTRING_OUT_OF_LINE_ASSIGN	// MATCH-ONLY: 0x00720b30 calls the string's assign (0x00403b49)
#include "unsorted/fn_0041a2f0_ostream.h"
#include <functional>
#include <list>
#include <map>
#include <new>
#include <string>
#include <vector>

#define TLANGUAGETAG_OWN_SMART_POINTER	// MATCH-ONLY: the smart pointer of tLanguageTag is specialized below

#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"

// MATCH-ONLY: the base smart pointer of tLanguageTag, whose name the symbol table gives a body the
// linker shares, is specialized so that its constructor (0x007227b0) stays a call. The other members
// are the SDK's.
template<> class tConstSmartPtr<tLanguageTag>
{
public:
	tConstSmartPtr() : fObject( NULL ) {}
	tConstSmartPtr( const tLanguageTag* pObject );
	~tConstSmartPtr()
	{
		if( fObject != NULL )
			( (tRefCount*)fObject )->Release();
	}

	bool IsValid() const { return fObject != NULL; }
	const tLanguageTag* Get() const { return fObject; }

protected:
	tLanguageTag* fObject;
};

template<> class tSmartPtr<tLanguageTag> : public tConstSmartPtr<tLanguageTag>
{
public:
	tSmartPtr() {}
	~tSmartPtr();
};

#include "unsorted/fn_00720b30_ptr.h"








// MATCH-ONLY: the map of requests as 0x00720b30 inserts into it (0x00720ee0), specialized with the
// library's types and that member only, so that it stays a call. The values are of a type of their
// own: the symbol table names the insert for vectors of tDatabaseObject*, the name 0x00704720 calls
// 0x007060e0 by.
class fn_00720ee0_object;
typedef std::vector< fn_00720ee0_object* > fn_00720ee0_value;
namespace std
{
template<> class map< long, fn_00720ee0_value >
{
public:
	typedef pair< const long, fn_00720ee0_value > value_type;
	struct _Kfn :
		public unary_function< value_type, long > {
		const long& operator()( const value_type& _X ) const { return _X.first; }
	};
	typedef _Tree< long, value_type, _Kfn, less< long >, allocator< fn_00720ee0_value > > _Imp;
	typedef _Imp::iterator iterator;

	pair< iterator, bool > insert( const value_type& _X );
};
}
typedef std::map< long, fn_00720ee0_value > fn_00720ee0_index;

#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadEvent.h"
#include "Switch/SwitchDirectory.h"
#include "unsorted/fn_0042a0e4_guard.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/fn_00677940_vector.h"
#include "unsorted/fn_006d2e00_tree.h"
#include "unsorted/fn_00720d50_vector.h"
#include "unsorted/fn_00722310_elem.h"
#include "unsorted/tJobManager.h"
namespace std { template<> void _Construct( pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> >* _P, const pair<const tLanguageTag::eType, tSmartPtr<tLanguageTag> >& _V ); }	// MATCH-ONLY: called (0x00722470), never emitted here

// MATCH-ONLY: the map's Lock and its pointer's Done are bodies the linker shares; the symbol table
// names them for the job manager's list.
typedef std::list< tJobManager::tJob > fn_0071bcf0_list;
typedef tSingleAccessWrapper< fn_0071bcf0_list > fn_0071bcf0_wrapper;

template<> inline fn_0071bcf0_list& tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::operator*()
{
	tOptex::tGuard guard( &fAccess );
	return *fPointer;
}

// MATCH-ONLY: the guard with its destructor in view, which 0x00720b30 expands here only.
template<> inline fn_0071bcf0_list* tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::operator->()
{
	fn_00429a18_guard guard( &fAccess );
	return fPointer;
}

template<> inline bool tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::IsValid() const
{
	return fPointer != NULL;
}

// MATCH-ONLY: the locals and the test by IsValid. VC6 weighs a body before it expands it: with these the
// early return of 0x00720b30 calls Done (0x0072cae0) and its end expands it, as in the original; written
// as in Switch/SwitchDirectory.cpp, both expand it.
template<> inline void tAccessPointer< fn_0071bcf0_list, fn_0071bcf0_wrapper >::Done()
{
	fn_0042a0e4_guard guard( &fAccess );
	if( IsValid() )
	{
		const fn_0071bcf0_wrapper* pointerGuard = fPointerGuard;
		tOptex* optex = &pointerGuard->fPointerOptex;
		optex->Leave();
		fn_0071bcf0_list* none = NULL;
		fPointer = none;
	}
}

// Declared only, so that they stay calls.
template<> fn_00613c70_tree::iterator fn_00613c70_tree::erase( iterator _F, iterator _L );
namespace std
{
template<> void _Distance( set<fn_00722310_elem>::iterator _F, set<fn_00722310_elem>::iterator _L, unsigned int& _N );
template<> void _Construct( fn_00720b30_ptr* _P, const fn_00720b30_ptr& _V );	// 0x00722420
}

// HYPOTHESIS: a request for a connection's address that a thread waits on; the class is not
// recovered. The bytes show the reference count, the event and the string only.
class fn_00720b30_request : public tRefCount
{
public:
	// HYPOTHESIS: one inline member, because the original reads the request's pointer once for both.
	void SetAddress( const std::string& address )
	{
		field_14 = address;
		field_08.Signal();
	}

	tThreadEvent field_08;
	std::string field_14;
};

// HYPOTHESIS: the map's value_type, fn_00721100_pair of fn_00721000.cpp as 0x00720b30 uses it; its constructor (0x00721100) is a call.
class fn_00720b30_pair
{
public:
	fn_00720b30_pair( const long& key, const fn_00720b30_ptr& value );

	long first;
	fn_00720b30_ptr second;
};

// HYPOTHESIS: the map of requests by switch ID, with the nodes of the language tags' multimap, whose
// range erase it shares. No symbol names its equal_range.
class fn_00720ee0_map : public fn_00613c70_tree
{
public:
	std::pair< iterator, iterator > fn_00721260( const long& _Kv );

	// The library's operator[].
	fn_00720b30_ptr& operator[]( const long& _Kv )
	{
		fn_00720ee0_index::iterator _P = ( (fn_00720ee0_index*)this )->insert( (const fn_00720ee0_index::value_type&)fn_00720b30_pair( _Kv, fn_00720b30_ptr() ) ).first;
		return (fn_00720b30_ptr&)(*_P).second;
	}
	// The library's erase by key.
	size_type eraseKey( const long& _Kv )
	{
		std::pair< iterator, iterator > _P = fn_00721260( _Kv );
		size_type _N = 0;
		std::_Distance( *(fn_00722310_tree::iterator*)&_P.first, *(fn_00722310_tree::iterator*)&_P.second, _N );
		erase( _P.first, _P.second );
		return _N;
	}
};

// Hands the address of a connection to the thread that asked for it.



// FUNCTION: STARFLEETOP 0x00720b30
void nSwitch::tSwitchDirectory::fn_00720b30( long switchID, const std::string& address )
{
	fn_0071bcf0_wrapper::iPtr requests = ( (fn_0071bcf0_wrapper&)field_d0 ).Lock();
	tConstSmartPtr<tLanguageTag> request( ( (fn_00720ee0_map&)*requests )[ switchID ].Get() );
	if( !request.IsValid() )
	{
		nLog::report( nLog::warning << "Receved InformConnectionAddress for " << switchID << " but there is no record for it, throwing it out" );
		return;
	}

	( (fn_00720b30_request*)request.Get() )->SetAddress( address );
	( (fn_00720ee0_map*)requests.operator->() )->eraseKey( switchID );
}

// HYPOTHESIS: the library's fill and copy_backward for the smart pointers; no symbol names them.
void fn_00722370( tSmartPtr<tLanguageTag>* _F, tSmartPtr<tLanguageTag>* _L, const tSmartPtr<tLanguageTag>& _X );
tSmartPtr<tLanguageTag>* fn_007223c0( tSmartPtr<tLanguageTag>* _F, tSmartPtr<tLanguageTag>* _L, tSmartPtr<tLanguageTag>* _X );

#include "unsorted/fn_007226f0_owner.h"

// MATCH-ONLY: the cast names the scalar's conversion as it is claimed.
// FUNCTION: STARFLEETOP 0x00720d30
int32u nSwitch::tSwitchDirectory::fn_00720d30()
{
	return ( (const fn_007226f0_owner&)field_30 ).fn_007226f0();
}

// MATCH-ONLY: the vector's helpers by the names the symbol table gives the shared bodies; the first
// copy and fill of the insert are expanded, as the library writes them.
class fn_00720d50_helpers : public std::vector< tSmartPtr<tLanguageTag> >
{
public:
	typedef tSmartPtr<tLanguageTag> tElem;

	void Destroy( tElem* _F, tElem* _L ) { _Destroy( _F, _L ); }
	tElem* Ucopy( const tElem* _F, const tElem* _L, tElem* _P ) { return _Ucopy( _F, _L, _P ); }
	void Ufill( tElem* _F, unsigned int _N, const tElem& _X ) { _Ufill( _F, _N, _X ); }

	tElem* UcopyExpanded( const tElem* _F, const tElem* _L, tElem* _P )
	{
		for( ; _F != _L; ++_P, ++_F )
			std::_Construct( (fn_00720b30_ptr*)_P, (const fn_00720b30_ptr&)*_F );
		return _P;
	}
	void UfillExpanded( tElem* _F, unsigned int _N, const tElem& _X )
	{
		for( ; 0 < _N; --_N, ++_F )
			std::_Construct( (fn_00720b30_ptr*)_F, (const fn_00720b30_ptr&)_X );
	}
};

// The library's vector::insert( iterator, const T& ) with the insert of n copies expanded for one.
// HYPOTHESIS: every byte agrees; the difference is the name of the elements' _Construct (0x00722420),
// which the symbol table also gives to 0x0072d100, the body 0x0072ae00 means by it.
// FUNCTION: STARFLEETOP 0x00720d50
fn_00720d50_vector::iterator fn_00720d50_vector::fn_00720d50( iterator _P, const tSmartPtr<nSwitch::tInterSwitchConnection>& _X )
{
	typedef fn_00720d50_helpers::tElem tElem;
	fn_00720d50_helpers* helpers = (fn_00720d50_helpers*)this;
	const tElem& value = (const tElem&)_X;
	const size_type _M = 1;

	size_type _O = _P - begin();
	if( _End - _Last < _M )
	{
		size_type _N = size() + ( _M < size() ? size() : _M );
		iterator _S = allocator.allocate( _N, (void*)0 );
		iterator _Q = (iterator)helpers->UcopyExpanded( (tElem*)_First, (tElem*)_P, (tElem*)_S );
		helpers->UfillExpanded( (tElem*)_Q, _M, value );
		helpers->Ucopy( (tElem*)_P, (tElem*)_Last, (tElem*)( _Q + _M ) );
		helpers->Destroy( (tElem*)_First, (tElem*)_Last );
		allocator.deallocate( _First, _End - _First );
		_End = _S + _N;
		_Last = _S + ( (fn_00677940_vector*)this )->size() + _M;
		_First = _S;
	}
	else if( _Last - _P < _M )
	{
		helpers->Ucopy( (tElem*)_P, (tElem*)_Last, (tElem*)( _P + _M ) );
		helpers->Ufill( (tElem*)_Last, _M - ( _Last - _P ), value );
		fn_00722370( (tElem*)_P, (tElem*)_Last, value );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		helpers->Ucopy( (tElem*)( _Last - _M ), (tElem*)_Last, (tElem*)_Last );
		fn_007223c0( (tElem*)_P, (tElem*)( _Last - _M ), (tElem*)_Last );
		fn_00722370( (tElem*)_P, (tElem*)( _P + _M ), value );
		_Last += _M;
	}
	return begin() + _O;
}

// The members that the original shares between its trees, by the names the symbol table has.
// MATCH-ONLY: declared only, so that they are called (0x007217a0, 0x006d40d0), not expanded.
template<> fn_00613c70_tree::iterator fn_00613c70_tree::_Insert( _Nodeptr _X, _Nodeptr _Y, const value_type& _V );
typedef std::map< char, long >::_Imp fn_006d40d0_tree;
template<> void fn_006d40d0_tree::iterator::_Dec();

// MATCH-ONLY: the library tree's insert( value ) for the map of requests, with those members.
class fn_00720ee0_tree : public fn_00613c70_tree
{
public:
	typedef fn_00720ee0_index::iterator iShared;
	typedef std::pair< iShared, bool > _Pairib;

	static const long& _Key( _Nodeptr _P ) { return (const long&)_Value( _P ).first; }
	static const long& _Key( const value_type& _V ) { return (const long&)_V.first; }

	_Pairib insert( const value_type& _V )
	{
		std::less< long > compare;
		_Nodeptr _X = _Root();
		_Nodeptr _Y = _Head;
		bool _Ans = true;
		while( _X != _Nil )
		{
			_Y = _X;
			_Ans = compare( _Key( _V ), _Key( _X ) );
			_X = _Ans ? _Left( _X ) : _Right( _X );
		}
		if( _Multi )
			return _Pairib( (const iShared&)_Insert( _X, _Y, _V ), true );
		iterator _P = iterator( _Y );
		if( !_Ans )
			;
		else if( _P == begin() )
			return _Pairib( (const iShared&)_Insert( _X, _Y, _V ), true );
		else
			( (fn_006d40d0_tree::iterator&)_P )._Dec();
		if( compare( _Key( _P._Mynode() ), _Key( _V ) ) )
			return _Pairib( (const iShared&)_Insert( _X, _Y, _V ), true );
		return _Pairib( (const iShared&)_P, false );
	}
};

// The library's insert( value ) of the map of requests.
// FUNCTION: STARFLEETOP 0x00720ee0
std::pair< fn_00720ee0_index::iterator, bool > std::map< long, fn_00720ee0_value >::insert( const value_type& _X )
{
	fn_00720ee0_tree::_Pairib _Ans = ( (fn_00720ee0_tree*)this )->insert( *(const fn_00720ee0_tree::value_type*)&_X );
	return fn_00720ee0_tree::_Pairib( _Ans.first, _Ans.second );
}

// The library's constructor of the tree of map<char, eMapObjectType>.
// MATCH-ONLY: written as a specialization so that the unit emits it.
// FUNCTION: STARFLEETOP 0x00720fd0
template<> std::_Tree< char, std::pair< const char, eMapObjectType >, std::map< char, eMapObjectType >::_Kfn, std::less< char >, std::allocator< eMapObjectType > >::_Tree( const std::less< char >& _Parg, bool _Marg, const std::allocator< eMapObjectType >& _Al )
	: allocator( _Al ), key_compare( _Parg ), _Multi( _Marg )
{
	_Init();
}

// MATCH-ONLY: a user that does not expand it, so that the specialization above is emitted.
#pragma inline_depth( 0 )
void fn_emit_00720fd0( void* tree )
{
	new ( tree ) std::map< char, eMapObjectType >::_Imp( std::less< char >(), false, std::allocator< eMapObjectType >() );
}
#pragma inline_depth()

// MATCH-ONLY: the smart pointer's destructor, after the functions that call the game's copy: the map's
// value (0x00720d40), whose destructor VC6 compiles last, expands it, as the claimed copy does.
inline tSmartPtr<tLanguageTag>::~tSmartPtr() {}
