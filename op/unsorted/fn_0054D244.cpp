#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: the original calls the out-of-line tBuffer::Read (0x00428313)
// Unit:      unsorted/fn_0054D244.cpp
// Functions: 0x0054d244 to 0x0054d5da, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/Database/DatabaseObjectUpdate.h"
#include <vector>
#include <new>

#include "unsorted/fn_0054d279_owner.h"










// The library's vector::~vector for tDatabaseObjectUpdate.
// FUNCTION: STARFLEETOP 0x0054d244
template<> std::vector< nDatabase::tDatabaseObjectUpdate >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// FUNCTION: STARFLEETOP 0x0054d279
int fn_0054d279_owner::fn_0054d279(int a1)
{
	return fn_0054d28a(m_8, 1, a1);
}

// The element's construction is claimed below, at 0x0054d5ad.
namespace std { template<> inline void _Construct( nDatabase::tDatabaseObjectUpdate* _P, const nDatabase::tDatabaseObjectUpdate& _V ); }

// HYPOTHESIS: an STL vector (an allocator byte, then first, last and end).
struct fn_0054d28a_vector
{
	char m00;
	nDatabase::tDatabaseObjectUpdate *_First;
	nDatabase::tDatabaseObjectUpdate *_Last;
	nDatabase::tDatabaseObjectUpdate *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(nDatabase::tDatabaseObjectUpdate *_F, nDatabase::tDatabaseObjectUpdate *_L)
		{for (; _F != _L; ++_F)
			_F->~tDatabaseObjectUpdate(); }
	nDatabase::tDatabaseObjectUpdate *_Ucopy(const nDatabase::tDatabaseObjectUpdate *_F,
		const nDatabase::tDatabaseObjectUpdate *_L, nDatabase::tDatabaseObjectUpdate *_P)
		{for (; _F != _L; ++_P, ++_F)
			std::_Construct(_P, *_F);
		return (_P); }
	void _Ufill(nDatabase::tDatabaseObjectUpdate *_F, unsigned int _N, const nDatabase::tDatabaseObjectUpdate &_X)
		{for (; 0 < _N; --_N, ++_F)
			std::_Construct(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	nDatabase::tDatabaseObjectUpdate *_Allocate(int _N, nDatabase::tDatabaseObjectUpdate *)
		{if (_N < 0)
			_N = 0;
		return ((nDatabase::tDatabaseObjectUpdate *)operator new((unsigned int)_N * sizeof (nDatabase::tDatabaseObjectUpdate))); }
	void _Fill(nDatabase::tDatabaseObjectUpdate *_F, nDatabase::tDatabaseObjectUpdate *_L,
		const nDatabase::tDatabaseObjectUpdate &_X)
		{for (; _F != _L; ++_F)
			_F->operator=(_X); }
	nDatabase::tDatabaseObjectUpdate *_Copy_backward(nDatabase::tDatabaseObjectUpdate *_F,
		nDatabase::tDatabaseObjectUpdate *_L, nDatabase::tDatabaseObjectUpdate *_X)
		{while (_F != _L)
			(--_X)->operator=(*--_L);
		return (_X); }
};

// MATCH-ONLY: the class above declares this member as returning int for the tail call in
// 0x0054d279; the original body sets no result.
#pragma warning(disable : 4716)
// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x0054d28a
int fn_0054d279_owner::fn_0054d28a(int a1, int a2, int a3)
{
	fn_0054d28a_vector *v = (fn_0054d28a_vector*)this;
	nDatabase::tDatabaseObjectUpdate *_P = (nDatabase::tDatabaseObjectUpdate*)a1;
	unsigned int _M = a2;
	const nDatabase::tDatabaseObjectUpdate &_X = *(const nDatabase::tDatabaseObjectUpdate*)a3;

	if ((unsigned int)(v->_End - v->_Last) < _M)
		{unsigned int _N = v->size() + (_M < v->size() ? v->size() : _M);
		nDatabase::tDatabaseObjectUpdate *_S = v->_Allocate(_N, (nDatabase::tDatabaseObjectUpdate *)0);
		nDatabase::tDatabaseObjectUpdate *_Q = v->_Ucopy(v->_First, _P, _S);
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

// The vector members the stream operator uses are only declared, so that they are called.
template<> std::vector< nDatabase::tDatabaseObjectUpdate >::iterator std::vector< nDatabase::tDatabaseObjectUpdate >::erase( iterator _F, iterator _L );
template<> void std::vector< nDatabase::tDatabaseObjectUpdate >::reserve( size_type _N );

namespace nDataStore
{

// MATCH-ONLY: written as a specialization so the copy's body sits in this unit.
// FUNCTION: STARFLEETOP 0x0054d4c0
template<> tInput& operator>>( tInput& input, std::vector< nDatabase::tDatabaseObjectUpdate >& value )
{
	value.clear();

	int32u size = 0;
	input.Read( (byte*)&size, sizeof( size ) );

	value.reserve( size );

	for( int i = 0; i < size; i++ )
	{
		nDatabase::tDatabaseObjectUpdate type;
		input >> type;
		// MATCH-ONLY: push_back, called as the claim of its body declares it.
		((fn_0054d279_owner*)&value)->fn_0054d279( (int)&type );
	}

	return input;
}

};

// HYPOTHESIS: the vector's stream output, under the name its caller declares.
// FUNCTION: STARFLEETOP 0x0054d554
nDataStore::tOutput& fn_0054d554( nDataStore::tOutput& output, const std::vector< nDatabase::tDatabaseObjectUpdate >& updates )
{
	int32u size = updates.size();
	output.Write( (const byte*)&size, sizeof( size ) );

	for( std::vector< nDatabase::tDatabaseObjectUpdate >::const_iterator i = updates.begin();
		 i != updates.end();
		 i++ )
	{
		output << *i;
	}

	return output;
}

// HYPOTHESIS: the library allocator's construct() instantiation for tDatabaseObjectUpdate.
namespace std {
// FUNCTION: STARFLEETOP 0x0054d5ad
template<> inline void _Construct( nDatabase::tDatabaseObjectUpdate* _P, const nDatabase::tDatabaseObjectUpdate& _V )
{
	new ((void*)_P) nDatabase::tDatabaseObjectUpdate( _V );
} }

// MATCH-ONLY: never called; makes VC6 emit the specialization above.
void (*fn_0054d5ad_use)( nDatabase::tDatabaseObjectUpdate*, const nDatabase::tDatabaseObjectUpdate& ) = &std::_Construct;

// MATCH-ONLY: never called; it makes the compiler emit the vector destructor above out of line.
#pragma inline_depth( 0 )
void fn_0054d244_use( std::vector< nDatabase::tDatabaseObjectUpdate >* p )
{
	p->~vector();
}
#pragma inline_depth()

namespace nDatabase
{

// FUNCTION: STARFLEETOP 0x0054d5da
tDatabaseObjectUpdate& tDatabaseObjectUpdate::operator=( const tDatabaseObjectUpdate& update )
{
	// MATCH-ONLY: the base's implicit assignment, written out: VC6 refuses the qualified call.
	fObjectID = update.fObjectID;
	fObjectVersion = update.fObjectVersion;
	field_0c = update.field_0c;
	field_1c = update.field_1c;
	field_20 = update.field_20;
	return *this;
}

};
