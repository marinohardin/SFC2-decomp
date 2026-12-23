#include "unsorted/tListMember.h"
#include "Tiger/tsay.h"
#include "Tiger/tFSSession.h"
#include "Tiger/tCountMap.h"

// HYPOTHESIS: the template's one definition, kept in this unit, as its callers in other units call
// it out of line.
// FUNCTION: STARFLEETOP 0x00621250
template <class tCookieType, class tObjectType>
tCookieType tCookieManager<tCookieType,tObjectType>::mMake( tObjectType &item )
{
	tCookieType	ret;

	if ( fValues.fn_00621250_count( item ) != 0 )
		ret = fValues.fn_00621250_addUse( item );
	else
	{
		ret.fCookie = f_00++;
		item.mCookie( ret );
		// MATCH-ONLY: set again, with no effect on the code: without this call's share of the inline
		// budget VC6 expands one more of the queues' assignments below than the original does.
		item.mCookie( ret );
		fValues.fMaps[ret.fCookie & 0xff][ret] = item;
	}
	return ret;
}

// MATCH-ONLY: makes VC6 emit mMake (STARFLEETOP 0x00621250) in this unit.
template class tCookieManager<tSession,tFSSession>;

// FUNCTION: STARFLEETOP 0x00621470
tListMember &tListMember::operator=(tListMember &aMember)
{
    mPrevious = aMember.mPrevious;
    mNext = aMember.mNext;
    return *this;
}
