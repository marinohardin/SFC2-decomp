// Unit:      unsorted/fn_00576E12.cpp
// Functions: 0x00576e12 to 0x00576edb, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/FileDatabaseMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

typedef nDatabase::tFileDatabaseMgr::tDatabaseInfo fn_00576edb_elem;

// The library's construct() instantiation for tDatabaseInfo (unsorted/fn_00577000.cpp).
void fn_00577111(fn_00576edb_elem* _P, const fn_00576edb_elem& _V);

// HYPOTHESIS: 0x00576a95 is the element's assignment.
#include "unsorted/fn_00576a95_owner.h"




// HYPOTHESIS: an STL vector of 44-byte elements (an allocator byte, then first, last and end).
struct fn_00576edb_vector
{
	char m00;
	fn_00576edb_elem *_First;
	fn_00576edb_elem *_Last;
	fn_00576edb_elem *_End;

	unsigned int size() const
		{return (_First == 0 ? 0 : _Last - _First); }
	void _Destroy(fn_00576edb_elem *_F, fn_00576edb_elem *_L)
		{for (; _F != _L; ++_F)
			_F->~fn_00576edb_elem(); }
	fn_00576edb_elem *_Ucopy(const fn_00576edb_elem *_F, const fn_00576edb_elem *_L,
		fn_00576edb_elem *_P)
		{for (; _F != _L; ++_P, ++_F)
			fn_00577111(_P, *_F);
		return (_P); }
	void _Ufill(fn_00576edb_elem *_F, unsigned int _N, const fn_00576edb_elem &_X)
		{for (; 0 < _N; --_N, ++_F)
			fn_00577111(_F, _X); }
	// HYPOTHESIS: the library's allocate, fill and copy_backward, inlined.
	fn_00576edb_elem *_Allocate(int _N, fn_00576edb_elem *)
		{if (_N < 0)
			_N = 0;
		return ((fn_00576edb_elem *)operator new((unsigned int)_N * sizeof (fn_00576edb_elem))); }
	void _Fill(fn_00576edb_elem *_F, fn_00576edb_elem *_L, const fn_00576edb_elem &_X)
		{for (; _F != _L; ++_F)
			((fn_00576a95_owner*)_F)->fn_00576a95(_X); }
	fn_00576edb_elem *_Copy_backward(fn_00576edb_elem *_F, fn_00576edb_elem *_L,
		fn_00576edb_elem *_X)
		{while (_F != _L)
			((fn_00576a95_owner*)(--_X))->fn_00576a95(*--_L);
		return (_X); }
	// HYPOTHESIS: insert(_P, _M, _X).
	void fn_00576edb(fn_00576edb_elem *_P, unsigned int _M, const fn_00576edb_elem &_X);
};

// HYPOTHESIS: the list at +0x1cc; fn_00576e12_entry and tCampaignInfo are probably one class.
// FUNCTION: STARFLEETOP 0x00576e12
const std::vector<fn_00576e12_entry>& tSFCFileDatabaseMgr::fn_00576e12()
{
	return (const std::vector<fn_00576e12_entry>&)m_0x1cc;
}

// The override in vtable slot 10 of tSFCFileDatabaseMgr: a save without version information gets
// a default version.
// FUNCTION: STARFLEETOP 0x00576e19
std::string tSFCFileDatabaseMgr::GetVersionInfo(const std::string& path)
{
	std::string version = tFileDatabaseMgr::GetVersionInfo(path);

	if (version.empty())
		return "2.0.0.2";

	return version;
}

// The override in vtable slot 2 of tSFCFileDatabaseMgr.
// FUNCTION: STARFLEETOP 0x00576eb1
nDatabase::tDatabase* tSFCFileDatabaseMgr::New(const tDatabaseInfo& info)
{
	throw "Should not get here";
}

// MATCH-ONLY: the library's push_back for tDatabaseInfo, written out as the explicit
// specialization so that it has source lines here: it passes the end (+8), a count of one and
// the value to the insert at 0x00576edb, under the name that function is claimed with.
// FUNCTION: STARFLEETOP 0x00576eca
template<>
void std::vector< fn_00576edb_elem >::push_back( const fn_00576edb_elem& _X )
{
	((fn_00576edb_vector*)this)->fn_00576edb( end(), 1, _X );
}

// MATCH-ONLY: never called; VC6 keeps the specialization of 0x00576eca inline and emits it only
// for a caller in this unit that does not expand it.
#pragma inline_depth( 0 )
void fn_00576eca_emit( std::vector< fn_00576edb_elem >& v, const fn_00576edb_elem& x )
{
	v.push_back( x );
}
#pragma inline_depth()

// HYPOTHESIS: the STL vector's insert(_P, _M, _X).
// FUNCTION: STARFLEETOP 0x00576edb
void fn_00576edb_vector::fn_00576edb(fn_00576edb_elem *_P, unsigned int _M, const fn_00576edb_elem &_X)
{
	if ((unsigned int)(_End - _Last) < _M)
		{unsigned int _N = size() + (_M < size() ? size() : _M);
		fn_00576edb_elem *_S = _Allocate(_N, (fn_00576edb_elem *)0);
		fn_00576edb_elem *_Q = _Ucopy(_First, _P, _S);
		_Ufill(_Q, _M, _X);
		_Ucopy(_P, _Last, _Q + _M);
		_Destroy(_First, _Last);
		operator delete(_First);
		_End = _S + _N;
		_Last = _S + size() + _M;
		_First = _S; }
	else if ((unsigned int)(_Last - _P) < _M)
		{_Ucopy(_P, _Last, _P + _M);
		_Ufill(_Last, _M - (_Last - _P), _X);
		_Fill(_P, _Last, _X);
		_Last += _M; }
	else if (0 < _M)
		{_Ucopy(_Last - _M, _Last, _Last);
		_Copy_backward(_P, _Last - _M, _Last);
		_Fill(_P, _P + _M, _X);
		_Last += _M; }
}
