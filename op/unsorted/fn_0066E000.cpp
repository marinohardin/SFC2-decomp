#include "Common/GenericFile.h"
#include "Tiger/tSndMemMgr.h"
#include "Tiger/tgSound.h"

// FUNCTION: STARFLEETOP 0x0066ead0
void tSoundMemoryBlock::mSetNumberOfBlocks(long num)
{
    fNumberOfBlocks = num;
}

// FUNCTION: STARFLEETOP 0x0066eae0
void tSoundSelection::mSetUserData(long userData)
{
    *(long*)&field_0x4[0x18] = userData;
}

// FUNCTION: STARFLEETOP 0x0066eaf0
void tSoundMemoryBlock::mSetAboutToBeRemovedByManagerCallback(void (*aboutToBeRemovedByManagerCallback)(long), long aboutToBeRemovedByManagerData)
{
    field_20 = aboutToBeRemovedByManagerData;
    field_24 = aboutToBeRemovedByManagerCallback;
}

// FUNCTION: STARFLEETOP 0x0066eb10
tGFItem* tGFItem::GetNext()
{
	return field_0018;
}
