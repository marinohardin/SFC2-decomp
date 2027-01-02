#include <list>

#include <vector>
#include "unsorted/tObject_0051e3ac_entry.h"

// The library vector's range erase for the target entries.
// MATCH-ONLY: the library's body written as an inline specialization, so that it has source lines.
// FUNCTION: STARFLEETOP 0x005208d2
template<> inline std::vector<tObject_0051e3ac_entry>::iterator std::vector<tObject_0051e3ac_entry>::erase( iterator _F, iterator _L )
{
    iterator _S = copy( _L, end(), _F );
    _Destroy( _S, end() );
    _Last = _S;
    return (_F);
}

// MATCH-ONLY: never called; it makes VC6 emit the specialization above.
std::vector<tObject_0051e3ac_entry>::iterator (std::vector<tObject_0051e3ac_entry>::*g_fn_005208d2)( std::vector<tObject_0051e3ac_entry>::iterator, std::vector<tObject_0051e3ac_entry>::iterator ) = &std::vector<tObject_0051e3ac_entry>::erase;

// The library's std::list<int>::_Buynode: a 0xc-byte node, linked to itself where no link is given.
// MATCH-ONLY: the library's body written as an inline specialization, so that it has source lines.
// FUNCTION: STARFLEETOP 0x0052090a
template<> inline std::list<int>::_Nodeptr std::list<int>::_Buynode( _Nodeptr _Narg, _Nodeptr _Parg )
{
    _Nodeptr _S = (_Nodeptr)allocator._Charalloc( 1 * sizeof( _Node ) );
    _Acc::_Next( _S ) = _Narg != 0 ? _Narg : _S;
    _Acc::_Prev( _S ) = _Parg != 0 ? _Parg : _S;
    return _S;
}

// MATCH-ONLY: never called; constructing the list makes VC6 emit the function above.
void fn_0052090a_use()
{
    new std::list<int>;
}

#include "unsorted/g_0096d858_Owner.h"

// HYPOTHESIS: a global at 0x0096e930; its name is not known.
// FUNCTION: STARFLEETOP 0x00520943
// FUNCTION: STARFLEETOP 0x00520954
g_0096d858_Owner g_0096e930;

#include "unsorted/tAIData.h"

// FUNCTION: STARFLEETOP 0x00520966
tAIData::tAIData(char param_1, int param_2)
    : m_10(param_1), field_14(param_2), field_18(0), field_1c(0)
{
}

#include "unsorted/tETrait.h"

#define TBASICFILE_EMIT_DISPOSE	// MATCH-ONLY: see Tiger/tbasicfile.h
#include "Tiger/tbasicfile.h"

// MATCH-ONLY: a pointer to the member, so that the inline function is emitted in this unit.
tBasicFile *(tBasicFile::*g_fn_00520990)( void ) = &tBasicFile::mDispose;

// FUNCTION: STARFLEETOP 0x0052099d
int tETrait::vfunction5( int aMode, tPoint3 *aPoint, float *aValue )
{
	return 1;
}

// FUNCTION: STARFLEETOP 0x005209db
const char* tAIData::vfunction6()
{
    return "AIData";
}

#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/fn_005288cb_Object.h"

// FUNCTION: STARFLEETOP 0x005209a3
// FUNCTION: STARFLEETOP 0x005209e1
tAIData::~tAIData()
{
    g_p0090bed4->fn_00523344( m_10 );
    delete (fn_005288cb_Object*)field_18;
}
