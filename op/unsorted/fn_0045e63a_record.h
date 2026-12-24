//	fn_0045e63a_record.h: the campaign record built at 0x0045e5f7.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045e63a_record_h
#define fn_0045e63a_record_h 1

#include "Common/DateAndTime.h"
#include "unsorted/tCampaignInfo.h"
#include "unsorted/fn_006cf2d0_object.h"

// HYPOTHESIS: the record built at 0x0045e5f7; its members are placed by their stack offsets.
// Named by its destructor 0x0045e63a (virtual, so the record derives from tCampaignInfo; its
// scalar deleting destructor is 0x005d426f). Neither the exe nor the SDK names the class.
// MATCH-ONLY: novtable, as the constructor 0x0045e5f7 stores no vftable.
// It is named on the declaration alone so that the manifest tool reads the definition.
class __declspec(novtable) fn_0045e63a_record;

class fn_0045e63a_record : public tCampaignInfo
{
public:
    fn_0045e63a_record();

    tDateAndTime m_168;
    fn_006cf2d0_object m_178;
};

// Defined in unsorted/fn_00461000.cpp (0x00461406).
namespace std
{
template<> void _Construct( fn_0045e63a_record* _P, const fn_0045e63a_record& _V );
}

#endif
