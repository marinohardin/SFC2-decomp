#include "Common/AutoPtr.h"
#include "unsorted/tSFCFileDatabaseMgr.h"

// The factory at 0x00576475 passes its tSFCFileDatabaseMgr owner to this shared assignment.
// MATCH-ONLY: 0x0060a84f is the folded SDK assignment. VC6 omits it when no code takes its address.
namespace std
{
// FUNCTION: STARFLEETOP 0x0060a84f
template<> auto_ptr<tSFCFileDatabaseMgr>& auto_ptr<tSFCFileDatabaseMgr>::operator=( const auto_ptr<tSFCFileDatabaseMgr>& other )
{
    if( _Ptr != other.get() )
    {
        if( _Owns )
            delete _Ptr;
        _Owns = other._Owns;
        _Ptr = other.release();
    }
    else if( other._Owns )
    {
        _Owns = true;
        other.release();
    }
    return *this;
}
}

// MATCH-ONLY: taking the address forces out-of-line emission of 0x0060a84f.
typedef std::auto_ptr<tSFCFileDatabaseMgr> tSFCFileDatabaseOwner;
tSFCFileDatabaseOwner& (tSFCFileDatabaseOwner::*fn_autoPtrAssignment())( const tSFCFileDatabaseOwner& )
{
    return &tSFCFileDatabaseOwner::operator=;
}
