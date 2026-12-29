//	tFormatStr_dtor.h: the tag bags and tFormatStr's inline destructor.
// Evidence:  the SDK libraries' symbols (the SDK ships no header for them)

#ifndef tFormatStr_dtor_h
#define tFormatStr_dtor_h 1

#include "Tiger/tstring.h"
#include "Tiger/tcglue.h"
#include "Tiger/tBag.h"
#include "Tiger/tFormatStr.h"
#include "Tiger/tstringtag.h"
#include "Tiger/tTagInfo.h"

class tTagItemBag : public tBaseItemBag {
public:
    tTagInfo* fData;

    // HYPOTHESIS: bag type 6 marks a tag item
    tTagItemBag(tTagInfo* data)
    {
        fBagType = 6;
        fData = data;
        mUpdateMasterMemInfo(sizeof(tTagItemBag));
    }
    virtual ~tTagItemBag();
};

// HYPOTHESIS: a bag of tags; adding a tag wraps it in a tTagItemBag
class tTagBag : public tItemBag {
public:
    tTagBag() {}


    long mAddItem(tTagInfo* data, char* label)
    {
        tTagItemBag* item = new tTagItemBag(data);
        if (item)
            return mAddToList(item, label);
        return 0;
    }
};

// MATCH-ONLY: inline, because the original (/Ob2) expanded this in the deleting destructor.
// Tiger/tFormatStr.cpp holds the claim of the deleting destructor (0x0062c7b0).
// FUNCTION: STARFLEETOP 0x0062c800
inline tFormatStr::~tFormatStr()
{
    delete m04;
    delete m0C;
    delete m08;
}

#endif	// tFormatStr_dtor_h
