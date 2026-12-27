// Unit:      unsorted/fn_00576E12.cpp
// Functions: 0x00576e12 to 0x00576edb, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Database/FileDatabaseMgr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

#include "unsorted/fn_00576edb_vector.h"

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
// specialization (inline, as other units' copies are) so that it has source lines here: it passes the end (+8),
// a count of one and the value to the insert at 0x00576edb, under the name that function is claimed with.
// FUNCTION: STARFLEETOP 0x00576eca
template<> inline void std::vector< fn_00576edb_elem >::push_back( const fn_00576edb_elem& _X )
{
	((fn_00576edb_vector*)this)->fn_00576edb( end(), 1, _X );
}

// MATCH-ONLY: never called; VC6 emits push_back (0x00576eca) only for a caller in this
// unit that does not expand it.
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
