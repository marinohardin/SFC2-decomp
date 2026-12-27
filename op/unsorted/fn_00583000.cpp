// Unit:      unsorted/fn_00583000.cpp
// Functions: 0x00583110 to 0x005838b1, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00583281_owner
{
public:
	int fn_00583281(int a1);
	int fn_005835f2(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

#include <new>
#include "unsorted/tMissionProfile.h"

#include <vector>

#include "Common/Log/LogStream.h"
#include "unsorted/fn_0053f25c_owner.h"
#include "unsorted/tMissionMatcherCtlrS.h"

// The string inserter (unsorted/fn_00404000.cpp).
std::ostream& __cdecl fn_00404e8a( std::ostream& os, const std::string& str );

class fn_00529d55_elem;
void fn_00583884(fn_00529d55_elem* _P, const fn_00529d55_elem& _V);

// MATCH-ONLY: the construct() of this element is claimed below as fn_00583884 (0x00583884).
// HYPOTHESIS: fn_00529d55_elem and fn_0053d60f_arg are one class under two names.
namespace std { template<> inline void _Construct( fn_0053d60f_arg* _P, const fn_0053d60f_arg& _V )
{
	fn_00583884( (fn_00529d55_elem*)_P, (const fn_00529d55_elem&)_V );
} }

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// MATCH-ONLY: inline in the SDK; Optex.h declares it only. With throw() no unwind state is set
// before the guard's release, as in unsorted/fn_00582BCF.cpp.
inline void tOptex::Leave() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections )
		{
			::LeaveCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		else if( --fpSharedInfo->fRecurseCount > 0 )
		{
			::InterlockedDecrement( &fpSharedInfo->fLockCount );
		}
		else
		{
			fpSharedInfo->fThreadId = 0;
			if( ::InterlockedDecrement( &fpSharedInfo->fLockCount ) > 0 )
			{
				::SetEvent( fEvent );
			}
		}
	}
}

template<> std::vector< tMissionProfile::tMissionInfo >::iterator std::vector< tMissionProfile::tMissionInfo >::erase( iterator _F, iterator _L );

// MATCH-ONLY: the cast names the vector's push_back by the class 0x00583281 is claimed on.
// FUNCTION: STARFLEETOP 0x00583110
void tMissionMatcherCtlrS::fn_00583110(std::vector<tMissionProfile::tMissionInfo>& missions)
{
	tOptex::tGuard guard( &field_08 );
	missions.clear();
	for( std::vector< fn_0053d60f_arg >::iterator i = field_1e4.begin(); i != field_1e4.end(); ++i )
	{
		tMissionProfile::tMissionInfo info( *i );
		( (fn_00583281_owner&)missions ).fn_00583281( (int)&info );
	}
}

// Points each profile at the mission of the same name.
// HYPOTHESIS: the parameter's class is the one 0x0053f25c is claimed on; its vector's elements are
// mission profiles.
// FUNCTION: STARFLEETOP 0x0058319a
void tMissionMatcherCtlrS::fn_0058319a(fn_0053f25c_owner& param_1)
{
	std::vector< tMissionProfile >& profiles = *(std::vector< tMissionProfile >*)param_1.fn_0053f25c();
	for( std::vector< tMissionProfile >::iterator profile = profiles.begin(); profile != profiles.end(); ++profile )
	{
		bool found = false;
		for( std::vector< fn_0053d60f_arg >::iterator i = field_1e4.begin(); i != field_1e4.end(); ++i )
		{
			if( i->field_14 == profile->field_0c.field_20 )
			{
				profile->field_0c.field_0c = i;
				found = true;
				break;
			}
		}
		if( !found )
		{
			fn_00404e8a( nLog::error << "Unknown mission loaded in tMissionProfiles (", i->field_14 ) << ")" << nLog::report;
			throw;
		}
	}
}

// The library's vector::~vector for fn_0053d60f_arg.
// FUNCTION: STARFLEETOP 0x0058324b
template<> std::vector< fn_0053d60f_arg >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// FUNCTION: STARFLEETOP 0x00583281
int fn_00583281_owner::fn_00583281(int a1)
{
	return fn_005835f2(m_8, 1, a1);
}

// The library's list::_Buynode (<list>) for tServCharacter.
// FUNCTION: STARFLEETOP 0x00583292
template<> std::list<tServCharacter>::_Nodeptr std::list<tServCharacter>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
	_Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
	_Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
	_Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
	return ( _S );
}

// MATCH-ONLY: never called; it reaches the protected _Buynode so that VC6 emits the copy above.
class fn_00583292_access : public std::list<tServCharacter>
{
public:
	void use() { _Buynode( 0, 0 ); }
};

void fn_00583292_use( fn_00583292_access* p )
{
	p->use();
}

// The library's vector::insert( iterator, size_type, const T& ) for fn_0053d60f_arg (0x0058337c).
template<> void std::vector< fn_0053d60f_arg >::insert( iterator _P, size_type _M, const fn_0053d60f_arg& _X );

// The game's out-of-line copy of the library's single-element vector::insert (<vector>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit, as
// unsorted/fn_0057E000.cpp does; the function below emits it out of line.
// FUNCTION: STARFLEETOP 0x005832b9
template<> inline std::vector< fn_0053d60f_arg >::iterator std::vector< fn_0053d60f_arg >::insert( iterator _P, const fn_0053d60f_arg& _X )
{
	size_type _O = _P - begin();
	insert( _P, 1, _X );
	return ( begin() + _O );
}

// MATCH-ONLY: never called; it makes VC6 emit 0x005832b9 out of line.
void fn_005832b9_use( std::vector< fn_0053d60f_arg >* p, const fn_0053d60f_arg& value )
{
	std::vector< fn_0053d60f_arg >::iterator (std::vector< fn_0053d60f_arg >::*add)( std::vector< fn_0053d60f_arg >::iterator, const fn_0053d60f_arg& ) = &std::vector< fn_0053d60f_arg >::insert;
	(p->*add)( p->begin(), value );
}

// The library's vector::erase( first, last ) for tMissionInfo.
// FUNCTION: STARFLEETOP 0x005832eb
template<> std::vector< tMissionProfile::tMissionInfo >::iterator std::vector< tMissionProfile::tMissionInfo >::erase( iterator _F, iterator _L )
{
	iterator _S = std::copy( _L, end(), _F );
	_Destroy( _S, end() );
	_Last = _S;
	return _F;
}

// MATCH-ONLY: never called; it makes the compiler emit the erase above out of line.
void fn_005832eb_use( std::vector< tMissionProfile::tMissionInfo >& missions )
{
	missions.clear();
}

#include <list>
#include "unsorted/tNewsStory.h"

// The library's list::erase( iterator ) (<list>).
// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x00583342
template<> std::list< tNewsStory >::iterator std::list< tNewsStory >::erase( iterator _P )
{
	_Nodeptr _S = (_P++)._Mynode();
	_Acc::_Next(_Acc::_Prev(_S)) = _Acc::_Next(_S);
	_Acc::_Prev(_Acc::_Next(_S)) = _Acc::_Prev(_S);
	allocator.destroy(&_Acc::_Value(_S));
	_Freenode(_S);
	--_Size;
	return (_P);
}

// MATCH-ONLY: never called; it makes VC6 emit the erase above.
void fn_00583342_use( std::list< tNewsStory >& stories )
{
	stories.erase( stories.begin() );
}

// The library's vector::insert( iterator, size_type, const T& ) (<vector>).
// FUNCTION: STARFLEETOP 0x0058337c
template<> void std::vector< fn_0053d60f_arg >::insert( iterator _P, size_type _M, const fn_0053d60f_arg& _X )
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
		std::fill( _P, _Last, _X );
		_Last += _M;
	}
	else if( 0 < _M )
	{
		_Ucopy( _Last - _M, _Last, _Last );
		std::copy_backward( _P, _Last - _M, _Last );
		std::fill( _P, _P + _M, _X );
		_Last += _M;
	}
}

// The element's construction is claimed below, at 0x005838b1.
void fn_005838b1(tMissionProfile::tMissionInfo* _P, const tMissionProfile::tMissionInfo& _V);

// HYPOTHESIS: an STL vector (an allocator byte, then first, last and end).
struct fn_005835f2_vector
{
	char m00;
	tMissionProfile::tMissionInfo *_First;
	tMissionProfile::tMissionInfo *_Last;
	tMissionProfile::tMissionInfo *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(tMissionProfile::tMissionInfo *_F, tMissionProfile::tMissionInfo *_L)
		{for (; _F != _L; ++_F)
			_F->~tMissionInfo(); }
	tMissionProfile::tMissionInfo *_Ucopy(const tMissionProfile::tMissionInfo *_F,
		const tMissionProfile::tMissionInfo *_L, tMissionProfile::tMissionInfo *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_005838b1(_P, *_F);
		return (_P); }
	void _Ufill(tMissionProfile::tMissionInfo *_F, unsigned int _N, const tMissionProfile::tMissionInfo &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_005838b1(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	tMissionProfile::tMissionInfo *_Allocate(int _N, tMissionProfile::tMissionInfo *)
		{if (_N < 0)
			_N = 0;
		return ((tMissionProfile::tMissionInfo *)operator new((unsigned int)_N * sizeof (tMissionProfile::tMissionInfo))); }
	void _Fill(tMissionProfile::tMissionInfo *_F, tMissionProfile::tMissionInfo *_L,
		const tMissionProfile::tMissionInfo &_X)
		{for (; _F != _L; ++_F)
			_F->operator=(_X); }
	tMissionProfile::tMissionInfo *_Copy_backward(tMissionProfile::tMissionInfo *_F,
		tMissionProfile::tMissionInfo *_L, tMissionProfile::tMissionInfo *_X)
		{while (_F != _L)
			(--_X)->operator=(*--_L);
		return (_X); }
};

// MATCH-ONLY: the class above declares this member as returning int for the tail call in
// 0x00583281; the original body sets no result.
#pragma warning(disable : 4716)
// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x005835f2
int fn_00583281_owner::fn_005835f2(int a1, int a2, int a3)
{
	fn_005835f2_vector *v = (fn_005835f2_vector*)this;
	tMissionProfile::tMissionInfo *_P = (tMissionProfile::tMissionInfo*)a1;
	unsigned int _M = a2;
	const tMissionProfile::tMissionInfo &_X = *(const tMissionProfile::tMissionInfo*)a3;

	if ((unsigned int)(v->_End - v->_Last) < _M)
		{unsigned int _N = v->size() + (_M < v->size() ? v->size() : _M);
		tMissionProfile::tMissionInfo *_S = v->_Allocate(_N, (tMissionProfile::tMissionInfo *)0);
		tMissionProfile::tMissionInfo *_Q = v->_Ucopy(v->_First, _P, _S);
		v->_Ufill(_Q, _M, _X);
		v->_Ucopy(_P, v->_Last, _Q + _M);
		v->_Destroy(v->_First, v->_Last);
		operator delete(v->_First);
		v->_End = _S + _N;
		v->_Last = _S + v->size() + _M;
		v->_First = _S; }
	else if ((unsigned int)(v->_Last - _P) < _M)
		{v->_Ucopy(_P, v->_Last, _P + _M);
		v->_Ufill(v->_Last, _M - (v->_Last - _P), _X);
		v->_Fill(_P, v->_Last, _X);
		v->_Last += _M; }
	else if (0 < _M)
		{v->_Ucopy(v->_Last - _M, v->_Last, v->_Last);
		v->_Copy_backward(_P, v->_Last - _M, v->_Last);
		v->_Fill(_P, _P + _M, _X);
		v->_Last += _M; }
}

#include "Common/Thread/SingleAccessWrapper.h"

class tObject_005391b0; template<> void tSingleAccessWrapper<tObject_005391b0>::Delete();	// defined in unsorted/fn_005FF000.cpp

// MATCH-ONLY: the destructor restated with throw(), as unsorted/fn_0059A000.cpp does: the original
// stores no try state before calling it. Its body is the one at 0x004296c8.
inline tOptex::~tOptex() throw()
{
	if (fUse != tThreadState::kIgnoreThreadObject) {
		if (fUseCriticalSections && fpSharedInfo != NULL)
			::DeleteCriticalSection(&fpSharedInfo->fCriticalSection);
		if (fEvent != NULL)
			::CloseHandle(fEvent);
		if (fFileMapping == NULL) {
			delete fpSharedInfo;
		} else {
			::UnmapViewOfFile(fpSharedInfo);
			::CloseHandle(fFileMapping);
		}
	}
}

#include "unsorted/tObject_00583828.h"

// FUNCTION: STARFLEETOP 0x00583828
tObject_00583828::tObject_00583828( void* object )
	: fpPointer( object ),
	fPointerOptex( tThreadState::GetCurThreadState()->DefaultThreadObjectUse() )
{
}

// HYPOTHESIS: a pointer at +0 and a tOptex at +4 whose cleanup is the Delete of
// tSingleAccessWrapper<tObject_005391b0> (0x005ff84a).
class fn_00583855_object
{
public:
	~fn_00583855_object();

	tObject_005391b0 *m_00;
	tOptex m_04;
};

// FUNCTION: STARFLEETOP 0x00583855
fn_00583855_object::~fn_00583855_object()
{
	((tSingleAccessWrapper<tObject_005391b0> *)this)->Delete();
}

#include <new>

#include "unsorted/tMissionProfile.h"

#include "unsorted/fn_00529d55_elem.h"
// The declaration that stood here is in that header; the blank lines keep this unit's
// line numbers.




// HYPOTHESIS: the library allocator's construct() instantiation for the class above.
// FUNCTION: STARFLEETOP 0x00583884
void fn_00583884(fn_00529d55_elem* _P, const fn_00529d55_elem& _V)
{
	new ((void*)_P) fn_00529d55_elem(_V);
}

// HYPOTHESIS: the library allocator's construct() instantiation for tMissionInfo.
// FUNCTION: STARFLEETOP 0x005838b1
void fn_005838b1(tMissionProfile::tMissionInfo* _P, const tMissionProfile::tMissionInfo& _V)
{
	new ((void*)_P) tMissionProfile::tMissionInfo(_V);
}

// MATCH-ONLY: never called; it makes the compiler emit the vector destructor above out of line.
#pragma inline_depth( 0 )
void fn_0058324b_use( std::vector< fn_0053d60f_arg >* p )
{
	p->~vector();
}
#pragma inline_depth()
