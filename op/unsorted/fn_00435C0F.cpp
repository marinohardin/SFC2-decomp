// Unit:      unsorted/fn_00435C0F.cpp
// Functions: 0x00435c0f to 0x00435fe6, 24 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tFSCookiePart.h"
#include "Tiger/twCoopThreadPart.h"
#include "unsorted/tChannelGroupManagerPart.h"
#include "unsorted/twView3DMgrDLL.h"
#include "unsorted/tList_00436293.h"
#include "unsorted/tQueue_twQueueName.h"

class twQueueName;

extern twView3DMgrDLL g_008ff168;
extern tChannelGroupManagerPart g_00903b40;
extern twCoopThreadPart g_00903d90;
// HYPOTHESIS: globals no unit defines yet; only their addresses are used here, so their types
// are not known.
class tgStrManager; extern tgStrManager g_008ff110;
class tBasicSoundFileManager; extern tBasicSoundFileManager g_008ff178;
class tAudioPriorityManagerPart; extern tAudioPriorityManagerPart g_00901700;
class tAudioFileInfoPart; extern tAudioFileInfoPart g_00903b70;
class twSoundPart; extern twSoundPart g_00903ba8;
class twMemoryPart; extern twMemoryPart g_00905a30;
class twDebugPart; extern twDebugPart g_00905a70;
extern char g_00905ad8;
extern char g_00905b00;

// HYPOTHESIS: the sum of twelve globals' addresses, whose result tMyApp::vfunction2 ignores.
// FUNCTION: STARFLEETOP 0x00435c0f
int fn_00435c0f()
{
	// MATCH-ONLY: written last first, as VC6 adds the addresses in the reverse order.
	return (int)&g_00905b00 + (int)&g_00905ad8 + (int)&g_008ff110 + (int)&g_00905a70
		+ (int)&g_00905a30 + (int)&g_00903d90 + (int)&g_00903ba8 + (int)&g_00901700
		+ (int)&g_00903b70 + (int)&g_00903b40 + (int)&g_008ff178 + (int)&g_008ff168;
}

// MATCH-ONLY: never called; makes VC6 emit tQueue<twQueueName>'s destructor (0x00435c4c), which is
// in unsorted/tQueue_twQueueName.h, out of line.
#pragma inline_depth( 0 )
void fn_00435c4c_use( tQueue<twQueueName> *queue )
{
	queue->tQueue<twQueueName>::~tQueue();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x00435c66
template <>
tFileSystemCookieManager<twVolume,twDir,twPath>::tFileSystemCookieManager()
{
	f_04 = 0;
}

// The manager throws when cookies are still counted; its maps' destructors are the compiler's.
// FUNCTION: STARFLEETOP 0x00435dcb
// FUNCTION: STARFLEETOP 0x00435cf2
template <>
tFileSystemCookieManager<twVolume,twDir,twPath>::~tFileSystemCookieManager()
{
	if (f_04 != 0)
		throw "Hey! you're leaking!\n";
}

// The deleting destructor of tQueue<twQueueName>, with its destructor expanded in it.
// FUNCTION: STARFLEETOP 0x00435d9f ??_G?$tQueue@VtwQueueName@@@@UAEPAXI@Z

// The cookie managers' destructors are the compiler's own, with the count maps' expanded in them.
// FUNCTION: STARFLEETOP 0x00435de7 ??1?$tCookieManager@VtVolume@@VtwVolume@@@@QAE@XZ

// HYPOTHESIS: the count maps of the volumes, directories and paths, as the sessions' below.
// FUNCTION: STARFLEETOP 0x00436123
// FUNCTION: STARFLEETOP 0x00435e04
template <>
tCountMap<tVolume,twVolume,std::less<tVolume> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// FUNCTION: STARFLEETOP 0x00435e27 ??1?$tCookieManager@VtDir@@VtwDir@@@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00436177
// FUNCTION: STARFLEETOP 0x00435e44
template <>
tCountMap<tDir,twDir,std::less<tDir> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// FUNCTION: STARFLEETOP 0x00435e67 ??1?$tCookieManager@VtPath@@VtwPath@@@@QAE@XZ

// FUNCTION: STARFLEETOP 0x004361cb
// FUNCTION: STARFLEETOP 0x00435e84
template <>
tCountMap<tPath,twPath,std::less<tPath> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// FUNCTION: STARFLEETOP 0x00435ea7 ??1?$tCookieManager@VtSession@@VtFSSession@@@@QAE@XZ

// HYPOTHESIS: the count map deletes the pairs of its list from the head, through their virtual
// destructor.
// FUNCTION: STARFLEETOP 0x00435f1c
// FUNCTION: STARFLEETOP 0x00435ec4
template <>
tCountMap<tSession,tFSSession,std::less<tSession> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00435ee4
// FUNCTION: STARFLEETOP 0x00435f00
template <> inline
tValueCountMap<tSession,tFSSession,std::less<tSession> >::~tValueCountMap()
{
}

// FUNCTION: STARFLEETOP 0x00435f38 ??1?$tCookieManager@VtVolIterator@@VtVolIterParent@@@@QAE@XZ

// FUNCTION: STARFLEETOP 0x00435fad
// FUNCTION: STARFLEETOP 0x00435f55
template <>
tCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::~tCountMap()
{
	while (fHead != 0)
	{
		tMapPair *pair = fHead;
		fHead = pair->fNext;
		delete pair;
	}
}

// MATCH-ONLY: the original's destructor body is empty; it only destroys the 256 maps.
// FUNCTION: STARFLEETOP 0x00435f75
// FUNCTION: STARFLEETOP 0x00435f91
template <> inline
tValueCountMap<tVolIterator,tVolIterParent,std::less<tVolIterator> >::~tValueCountMap()
{
}

// FUNCTION: STARFLEETOP 0x00435fc9 ??1?$tCookieManager@VtDirIterator@@VtDirIterParent@@@@QAE@XZ
