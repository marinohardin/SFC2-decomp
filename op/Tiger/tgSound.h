//	tgSound.h: the sound part, tgSoundPart, and the classes tgSound.cpp and taudiochannel.cpp
//	share with it.

#ifndef tgSound_h
#define tgSound_h

#include <string.h>

#include "Tiger/tsay.h"
#include "Tiger/tatomic.h"
#include "Tiger/tSndMemMgr.h"
#include "unsorted/tDynamicMemoryFreeListViaHandles.h"
#include "unsorted/t3DListenerProfile.h"

class tSoundChannel;
class tSoundChannelCommand;
// HYPOTHESIS: the original's name for this function pointer type is not known.
typedef void (*tUpdateSoundPositionFunction)(unsigned long, long);
class tSoundSelection;
class tInitSoundPartInfo;
class fn_0064fd10_Array;
class fn_ChannelLink;
class tChannelAttributes;
class t3DSoundProfile;
struct tPoint3;

// Sound errors raised while the sound interrupt runs are buffered and printed later, outside it.
void AddSoundErrorDuringInterrupt(const char* format, ...);
void PrintOutBufferedErrors();
extern tSay gSoundSay;

// HYPOTHESIS: tgSoundPart's channel list, held at 0x40. It shares tSoundCommandList's slots: 3
// the next handle, 26 removes a handle, 32 takes the handle given, 39 the member count.
class tSoundChannelList : public tDynamicMemoryFreeListViaHandles
{
public:
    // The destructor is the compiler's: the deleting destructor (0x0064fbc0) calls the base's.
    virtual tListMemberWithHandle* mGetListMemberWithHandleFromHandle(long handle);
};

// t3DListenerProfile, which tgSoundPart holds at 0x68, is declared in its own header.



// The vftable (0x00798f9c) holds tTimerResponse's three slots, then the destructor.
// HYPOTHESIS: tSoundTimerResponse derives from tTimerResponse and its size is a guess.
class tSoundTimerResponse
{
public:
    virtual void vfunction0();
    virtual unsigned long mGetIdentity();
    virtual void mSetIdentity(unsigned long identity);
    virtual ~tSoundTimerResponse() {}	// expanded in its deleting destructor (0x004356f0)
    long field_0x4[3];
};

// tSoundChannelFormat (tgsound.h in the original). Layout PROVEN by the bytes: the vtable at
// 0x007b70c0 has 27 slots, the five fields sit at 4-0x14 (setter and getter bodies at slots
// 2-11 read and write them in order). Slot names are the SDK library's symbols
// (?mSetBufferLength@tSoundChannelFormat@@UAEXJ@Z and the rest). The slots Tiger/twSound.cpp calls
// keep the name vfunction<slot> (an inline forwarder changes the instruction order): 2
// mSetBufferLength, 3 mGetBufferLength, 5 mGetNumChannels, 7 mGetSamplesPerSec, 9
// mGetBitsPerSample, 10 mSetSoundType, 11 mGetSoundType, 12 mGetBytesPerSample, 13 mGetBytesPerSec.
// 0x0064d870 (the sound-type getter) is exact as vfunction12, so slots 12 and 13 are unclaimed.
class tSoundChannelFormat
{
public:
    tSoundChannelFormat();
    virtual ~tSoundChannelFormat();
    tSoundChannelFormat& operator=(tSoundChannelFormat& other);
    virtual void mInit();
    virtual void vfunction2(long value);
    virtual long vfunction3();
    virtual void mSetNumChannels(long value);
    virtual long vfunction5();
    virtual void mSetSamplesPerSec(long value);
    virtual long vfunction7();
    virtual void mSetBitsPerSample(long value);
    virtual long vfunction9();
    virtual void vfunction10(long value);
    virtual long vfunction11();
    virtual long vfunction12();
    virtual long vfunction13();
    // The flag getters read bits of fSoundType (0x04 looping, 0x02 streaming, 0x08 3D, 0x01 static,
    // 0x10 fixed frequency, 0x20 recording channel, 0x40 locate in hardware, 0x80 locate in
    // software, 0x100 fixed pan, 0x200 fixed volume, 0x400 global sound, 0x800 retain selections).
    virtual unsigned char mAreWeLooping();
    virtual unsigned char mAreWeStreaming();
    virtual unsigned char mAreWe3D();
    virtual unsigned char mAreWeStatic();
    virtual unsigned char mAreWeFixedFrequency();
    virtual unsigned char mAreWeARecordingChannel();
    virtual unsigned char mTryToLocateInHardware();
    virtual unsigned char mTryToLocateInSoftware();
    virtual unsigned char mAreWeFixedPan();
    virtual unsigned char mAreWeFixedVolume();
    virtual unsigned char mAreWeAGlobalSound();
    virtual unsigned char mDoWeRetainSelections();
    virtual void mDump();


    long fBufferLength;
    long fNumChannels;
    long fSamplesPerSec;
    long fBitsPerSample;
    // The flag word the mAreWe getters read (names of the bits above from those getters)
    long fSoundType;
};

// Inline: ~tSoundChannel (0x00646660) has it expanded. The compiler generates the vector deleting
// destructor (0x00658990) from this definition; taudiochannel.cpp and tSoundChannelFormat.cpp emit them.
// FUNCTION: STARFLEETOP 0x00658990
// FUNCTION: STARFLEETOP 0x00646570
inline tSoundChannelFormat::~tSoundChannelFormat()
{
}

// t3DSoundProfile (tgsound.h in the original). Vtable 0x007b6fe8, 22 slots; slot names are the SDK
// library's symbols (?mSet3DSoundPosition@t3DSoundProfile@@UAEXMMM@Z and the rest). Each vector's
// three setters are declared pointer, by value, then x y z: MSVC lays an overload set out in
// reverse, and the exe's slots read x y z, by value, pointer (the first two share one body). Size
// 0x40 PROVEN by the size of tChannelAttributes below (its profile member sits at 0x18 and the
// class ends at 0x58).
// Slots 15, 17 and 19 carry their SDK names (mGet3DSoundReferenceDistance,
// mGet3DSoundConeAngleForNoAttenuation, mGet3DSoundConeAttenuationLevel). The vector getters keep
// the name vfunction<slot>, as Tiger/twSound.cpp calls them (an inline forwarder changes the
// instruction order): slot 5 is mGet3DSoundPosition, 9 mGet3DSoundOrientation, 13
// mGet3DSoundVelocity.
class t3DSoundProfile
{
public:
    t3DSoundProfile()
    {
        f3DSoundPosition.x = 0.0f;
        f3DSoundPosition.y = 0.0f;
        f3DSoundPosition.z = 1.0f;
        f3DSoundOrientation.x = 0.0f;
        f3DSoundOrientation.y = 0.0f;
        f3DSoundOrientation.z = -1.0f;
        f3DSoundVelocity.x = 0.0f;
        f3DSoundVelocity.y = 0.0f;
        f3DSoundVelocity.z = 0.0f;
        f3DSoundReferenceDistance = 1.0;
        f3DSoundConeAngleForNoAttenuation = 90.0f;
        f3DSoundConeAttenuationLevel = 50;
    }
    virtual ~t3DSoundProfile();
    virtual void mInit();
    virtual void mSet3DSoundPosition(tPoint3* aPoint);
    virtual void mSet3DSoundPosition(tPoint3 aPoint);
    virtual void mSet3DSoundPosition(float aX, float aY, float aZ);
    virtual tPoint3* vfunction5();
    virtual void mSet3DSoundOrientation(tPoint3* aPoint);
    virtual void mSet3DSoundOrientation(tPoint3 aPoint);
    virtual void mSet3DSoundOrientation(float aX, float aY, float aZ);
    virtual tPoint3* vfunction9();
    virtual void mSet3DSoundVelocity(tPoint3* aPoint);
    virtual void mSet3DSoundVelocity(tPoint3 aPoint);
    virtual void mSet3DSoundVelocity(float aX, float aY, float aZ);
    virtual tPoint3* vfunction13();
    virtual void mSet3DSoundReferenceDistance(double aDistance);
    virtual double mGet3DSoundReferenceDistance();
    virtual void mSet3DSoundConeAngleForNoAttenuation(float anAngle);
    virtual float mGet3DSoundConeAngleForNoAttenuation();
    virtual void mSet3DSoundConeAttenuationLevel(long aLevel);
    virtual long mGet3DSoundConeAttenuationLevel();
    virtual void mSet3DSoundCones(float anAngle, long aLevel);
    virtual void mDump();
    t3DSoundProfile& operator=(t3DSoundProfile& other);


    // The double makes the class 8-aligned, so the compiler pads the vtable pointer to 8.
    // HYPOTHESIS: the f names follow the getters' names and mDump's labels.
    tPoint3 f3DSoundPosition;
    tPoint3 f3DSoundOrientation;
    tPoint3 f3DSoundVelocity;
    double f3DSoundReferenceDistance;
    float f3DSoundConeAngleForNoAttenuation;
    long f3DSoundConeAttenuationLevel;  // HYPOTHESIS: long (stored as the integer 50)
};

// Inline, as are ~tChannelAttributes and ~tSoundChannel below: ~twStandardSoundChannel (0x00646bd0)
// has all three expanded.
// FUNCTION: STARFLEETOP 0x0064bb10
inline t3DSoundProfile::~t3DSoundProfile()
{
}

// tChannelAttributes (tgsound.h in the original). Vtable 0x007b7044, 30 slots; slot names are the
// SDK library's symbols. Overloads are declared pointer, by value, x y z, as in t3DSoundProfile.
// The setters at 12, 16, 20, 22, 24 and 26 carry their SDK names (the pointer overloads are
// declared first, as in t3DSoundProfile). Three slots keep the name vfunction<slot>: slot 4 is
// mSetPan, slot 8 mSet3DSoundProfile, and slot 6 (mSetVolume) is vfunction7, the symbol that
// 0x0064d860 has as an exact function, shared with tSoundChannelFormat::mSetBitsPerSample.
class tChannelAttributes
{
public:
    tChannelAttributes();
    virtual ~tChannelAttributes();
    virtual void mInit();
    virtual void mSetFrequency(long aFrequency);
    virtual long mGetFrequency();
    virtual void vfunction4(long aPan);
    virtual long mGetPan();
    virtual void vfunction7(long aVolume);
    virtual long mGetVolume();
    virtual void vfunction8(t3DSoundProfile* aProfile);
    virtual t3DSoundProfile* mGet3DSoundProfile();
    virtual void mSet3DSoundPosition(tPoint3* aPoint);
    virtual void mSet3DSoundPosition(tPoint3 aPoint);
    virtual void mSet3DSoundPosition(float aX, float aY, float aZ);
    virtual tPoint3* mGet3DSoundPosition();
    virtual void mSet3DSoundOrientation(tPoint3* aPoint);
    virtual void mSet3DSoundOrientation(tPoint3 aPoint);
    virtual void mSet3DSoundOrientation(float aX, float aY, float aZ);
    virtual tPoint3* mGet3DSoundOrientation();
    virtual void mSet3DSoundVelocity(tPoint3* aPoint);
    virtual void mSet3DSoundVelocity(tPoint3 aPoint);
    virtual void mSet3DSoundVelocity(float aX, float aY, float aZ);
    virtual tPoint3* mGet3DSoundVelocity();
    virtual void mSet3DSoundReferenceDistance(double aDistance);
    virtual double mGet3DSoundReferenceDistance();
    virtual void mSet3DSoundConeAngleForNoAttenuation(float anAngle);
    virtual float mGet3DSoundConeAngleForNoAttenuation();
    virtual void mSet3DSoundConeAttenuationLevel(long aLevel);
    virtual long mGet3DSoundConeAttenuationLevel();
    virtual void mSet3DSoundCones(float anAngle, long aLevel);
    virtual void mDump();


    // The t3DSoundProfile member makes the class 8-aligned, so the vtable pointer is padded to 8.
    // Offsets PROVEN by the setters at slots 2, 4 and 6 (+8, +0xc, +0x10) and the profile at +0x18
    // that slots 9-28 forward to; the f names are HYPOTHESIS (SDK getter names, mDump's labels).
    long mFrequency;  // 22050 at construction, so the frequency in Hz
    long mPan;
    long mVolume;     // 80 at construction
    t3DSoundProfile m3DSoundProfile;
};

// 0x00646550 is the scalar deleting form. unsorted/tChannelAttributes.cpp and
// unsorted/fn_00646000.cpp emit the two.
// FUNCTION: STARFLEETOP 0x00646550
// FUNCTION: STARFLEETOP 0x006461f0
inline tChannelAttributes::~tChannelAttributes() {}

enum eSoundChannelCommand {};
enum eSoundChannelUpdateMode {};
enum eSoundChannelStatus {};
// HYPOTHESIS: tSoundSelection is declared only as far as tSoundChannelCommand::mDump needs
// it: mDump is slot 43 of its vtable; earlier slots are not recovered yet.
class tSoundSelection
{
public:
    virtual void vfunction0(); virtual void vfunction1(); virtual void vfunction2(); virtual void vfunction3(); virtual void vfunction4(); virtual void vfunction5();
    virtual void vfunction6(long value);
    virtual void vfunction7(); virtual void vfunction8();
    virtual long vfunction9();
    virtual void vfunction10(long value);
    virtual void vfunction11(); virtual void vfunction12(); virtual void vfunction13();
    virtual void vfunction14(long value);
    virtual void vfunction15(); virtual void vfunction16(); virtual void vfunction17(); virtual void vfunction18(); virtual void vfunction19(); virtual void vfunction20();
    virtual void vfunction21(); virtual void* vfunction22(); virtual void vfunction23(); virtual void vfunction24(long value); virtual void vfunction25(long value);
    virtual long vfunction26();
    virtual long vfunction27();
    virtual void vfunction28(); virtual void vfunction29(); virtual void vfunction30(); virtual void vfunction31(); virtual void vfunction32(); virtual void vfunction33();
    virtual void vfunction34(); virtual void vfunction35(); virtual void vfunction36(); virtual void vfunction37(); virtual void vfunction38(); virtual void vfunction39();
    virtual void vfunction40(); virtual void vfunction41(); virtual tSoundSelection* vfunction42();
    virtual void mDump();
    // HYPOTHESIS: the slot of this virtual is not recovered; it is declared after mDump so that the
    // known slots keep their places.
    virtual unsigned char mGetSoundPartHasNoMoreUseForThis();
    // HYPOTHESIS: slot not recovered either; it may be one of the vfunction(long) slots above.
    virtual void mSetUserData(long userData);
#ifdef TSOUNDSELECTION_SET_DONE_PLAYING // MATCH-ONLY: only the unit that defines it
    // HYPOTHESIS: slot not recovered; declared last so that the known slots keep their places.
    virtual void mSetDonePlaying(void (*callback)(long));
#endif
    char field_0x4[0x20]; // mSetUserData writes the long at +0x1c
    unsigned char field_0x24;
};

// HYPOTHESIS: the vtable (0x007b713c) holds get/set pairs from slot 18 on; the names come from the
// exe's matched methods, assigned to slots by pairing each getter with its setter. Getters whose
// names are not recovered keep their slot number.
// tgSoundPart allocates its commands with new[], so the compiler generates a vector deleting
// destructor for this class (0x00650fc0); it has no source of its own and is claimed on the
// destructor's definition.
class tSoundChannelCommand : public tListMemberWithHandle
{
public:
    tSoundChannelCommand();
    virtual ~tSoundChannelCommand();
    virtual void mDump();
    virtual iTruth mIsInvalid();
    virtual void mMakeInvalid();
    virtual void mMakeAvailable();
    virtual iTruth mMakeUnavailable();
    virtual long vfunction14();
    virtual void vfunction15(long count);
    // HYPOTHESIS: slot 16 returns the command type; slot 14 the attachment count it waits for
    virtual long vfunction16();
    virtual void mSetSoundChannelCommand(eSoundChannelCommand command);
    virtual long vfunction18();
    virtual void mSetFrequency(long frequency);
    virtual long mGetPan();
    virtual void mSetPan(long pan);
    virtual long vfunction22();
    virtual void mSetVolume(long volume);
    virtual long vfunction24();
    virtual void mSetPriority(long priority);
    virtual long mGetUserData();
    virtual void mSetUserData(long userData);
    virtual long vfunction28();
    virtual void mSetFinishSoundCallback(void (*callback)(unsigned long, iTruth));
    virtual tChannelAttributes* mGetChannelAttributes();
    virtual void mSetChannelAttributes(tChannelAttributes* attributes);
    virtual tSoundSelection* vfunction32();
    virtual void mSetSoundSelection(tSoundSelection* selection);
    virtual t3DSoundProfile* mGet3DSoundProfile();
    virtual void mSet3DSoundProfile(t3DSoundProfile* profile);
    virtual tPoint3* mGet3DSoundPosition();
    virtual void mSet3DSoundPosition(tPoint3* position);
    virtual tPoint3* mGet3DSoundOrientation();
    virtual void mSet3DSoundOrientation(tPoint3* orientation);
    virtual tPoint3* mGet3DSoundVelocity();
    virtual void mSet3DSoundVelocity(tPoint3* velocity);
    virtual float mGet3DSoundConeAngleForNoAttenuation();
    virtual void mSet3DSoundConeAngleForNoAttenuation(float angle);
    virtual double mGet3DSoundReferenceDistance();
    virtual void mSet3DSoundReferenceDistance(double distance);
    virtual long mGet3DSoundConeAttenuationLevel();
    virtual void mSet3DSoundConeAttenuationLevel(long level);
    virtual long mGetUserPositionContext();
    virtual void mSetUserPositionContext(long context);
    virtual tUpdateSoundPositionFunction mGetUpdateSoundPositionFunction();
    virtual void mSetUpdateSoundPositionFunction(void (*function)(unsigned long, long));
    virtual double mGetMillisecondsBetweenUpdates();
    virtual void mSetMillisecondsBetweenUpdates(double milliseconds);
    virtual double mGetDelayImmediateCommandsUntilThisTime();
    virtual void mSetDelayImmediateCommandsUntilThisTime(double time);
    virtual double mGetTimeToTake();
    virtual void mSetTimeToTake(double timeToTake);
    virtual long mGetFinalVolume();
    virtual void mSetFinalVolume(long volume);

    // The names of the next three fields come from the mDump format string.
    long fExecuteAfterThisNumberAttaches;
    eSoundChannelCommand fSoundChannelCommand;
    // HYPOTHESIS: guards the command between the game and the sound interrupt
    tAtomicLock fAvailable;
    long field_0x3c;
    long field_0x40;
    long field_0x44[21];
    // HYPOTHESIS: inlined where tgSoundPart grows its command pool; the handle fields at 0x4 and
    // 0x8 and the word at 0x3c are not copied, and 0x40-0x97 is copied as one block
    tSoundChannelCommand& operator=(tSoundChannelCommand& other)
    {
        field_0c = other.field_0c;
        fExecuteAfterThisNumberAttaches = other.fExecuteAfterThisNumberAttaches;
        fSoundChannelCommand = other.fSoundChannelCommand;
        fAvailable = other.fAvailable;
        memmove(&field_0x40, &other.field_0x40, 0x58);
        field_0x98 = other.field_0x98;
        return *this;
    }
    long field_0x98;
    // HYPOTHESIS: tgSoundPart's command array (0xc) steps 0xa0 bytes per command; what sits at
    // 0x9c (or whether it is alignment after a double) is not recovered
    long field_0x9c;
};

// HYPOTHESIS: declared only as far as its mGetListMemberWithHandleFromHandle needs it; the list forwards the lookup to
// the sound part (tgSoundPart slot 129).
class tSoundCommandList : public tDynamicMemoryFreeListViaHandles
{
public:
    // The exe's destructor (0x00646b90, a public virtual by its symbol) is the base's inlined;
    // twSoundPart::mDuplicateSoundChannel's inlined channel constructor sets the base's fields
    // before this class's vtable, as an inlined base constructor does.
    virtual ~tSoundCommandList();
    virtual tListMemberWithHandle* mGetListMemberWithHandleFromHandle(long handle);
};
inline tSoundCommandList::~tSoundCommandList() {}

// The slots follow the exe's vtable of the class (0x007b6d1c, 122 slots). Slot 0 is the
// destructor and slots 1-8 are tListMemberWithHandle's, so tSoundChannel derives from it and
// overrides its mDump (slot 9). Slots the exe fills with _purecall are pure here; the derived
// channel classes fill them.
// HYPOTHESIS: the return types and arguments of the getters this unit does not call are not
// recovered; they are declared void with no argument. The command list at 0xcc is the
// delayed-command list (mGetFirstDelayedCommand reads it); its slot 26 adds a handle.
class tSoundChannel : public tListMemberWithHandle
{
public:
    // HYPOTHESIS: inline; twSoundPart::mDuplicateSoundChannel inlines it.
    tSoundChannel() { mInit(); }
    virtual ~tSoundChannel();
    virtual void mDump();
    virtual tSoundCommandList* mGetAttachmentsList();
    virtual iTruth mPlaySpecialLoop(long param_1, long param_2, long param_3, long param_4);
    virtual iTruth mEndSpecialLoop();
    virtual iTruth mAddDelayedCommand(long handle);
    virtual iTruth mAddImmediateCommand(long handle);
    virtual iTruth mAddAttachment(long handle);
    virtual iTruth mAddImmediateNonInterruptCommandCommand(long handle);
    virtual eSoundChannelUpdateMode mGetUpdateMode();
    virtual long mGetAmountThatCanBeAdded();
    virtual void mDone();
    virtual void mInit();
    virtual void mLockInData();
    virtual void mClearCommands();
    virtual void mClearAllCommands();
    virtual void mClearAttachments();
    virtual void mClearAllAttachments();
    virtual void mSetUpdateMode(eSoundChannelUpdateMode mode);
    virtual tSoundChannelCommand* mGetFirstImmediateNonInterruptCommand();
    virtual tSoundChannelCommand* mGetFirstImmediateCommand();
    virtual tSoundChannelCommand* mGetFirstDelayedCommand();
    virtual tSoundChannelCommand* mGetFirstAttachment();
    virtual tSoundSelection* mGetLastSelectionToAttach();
    virtual unsigned char mDoFillSelection(unsigned char param_1) = 0;
    virtual void vfunction33();
    virtual tSoundSelection* mGetSelectionToAttach();
    virtual tSoundChannelCommand* mGetFirstPlayingCommand();
    virtual void mClear();
    virtual void mClearAll();
    virtual void mReset(iTruth param_1);
    virtual iTruth mTestInList();
    virtual long mGetFrequency();
    virtual long mGetPan();
    virtual long mGetVolume();
    virtual long mGetChannelPriority();
    virtual tChannelAttributes* mGetChannelAttributes();
    virtual t3DSoundProfile* mGet3DSoundProfile();
    virtual tPoint3* mGet3DSoundPosition();
    virtual tPoint3* mGet3DSoundOrientation();
    virtual tPoint3* mGet3DSoundVelocity();
    virtual double mGet3DSoundReferenceDistance();
    virtual float mGet3DSoundConeAngleForNoAttenuation();
    virtual long mGet3DSoundConeAttenuationLevel();
    virtual eSoundChannelStatus vfunction52();
    virtual tSoundChannelFormat* mGetSoundChannelFormat();
    virtual long mGetBufferLength();
    virtual long mGetNumChannels();
    virtual long mGetBytesPerSample();
    virtual void vfunction57();
    virtual long mGetBitsPerSample();
    // HYPOTHESIS: tgSoundPart::mWeAutoRemoveChannel adds 0x1000 to the type read here.
    virtual long mGetSoundType();
    virtual void mSetSoundType(long type);
    virtual double mGetMillisecondsLeftToPlay();
    virtual void vfunction62(); virtual void vfunction63();
    virtual long mGetUserData();
    virtual void mSetUserData(long userData);
#ifdef TGSOUND_FINISH_FUNCTION	// MATCH-ONLY: unsorted/tSoundChannel.cpp names the callback type; the name moves a stack slot elsewhere
    virtual tFinishSoundFunction mGetFinishSoundCallback();
#else
    virtual void (*mGetFinishSoundCallback())(unsigned long, iTruth);
#endif
    virtual void mSetFinishSoundCallback(long callback);
    virtual long mGetTotalBytesLeftToPlay();
    virtual double mGetTotalNumberOfSecondsLeftToPlay();
    virtual long mGetNumberOfAttachments();
    virtual iTruth mAreWeLooping();
    virtual iTruth mAreWeStreaming();
    virtual iTruth mAreWe3D();
    virtual iTruth mAreWeStatic();
    virtual iTruth mAreWeFixedFrequency();
    virtual iTruth mAreWeARecordingChannel();
    virtual iTruth mTryToLocateInHardware();
    virtual iTruth mTryToLocateInSoftware();
    virtual iTruth mAreWeFixedPan();
    virtual iTruth mAreWeFixedVolume();
    virtual iTruth mAreWeAGlobalSound();
    virtual iTruth mDoWeRetainSelections();
    virtual iTruth mDoWeAutoRemoveChannel();
    virtual iTruth mDoWeAutoRemoveSelections();
    virtual unsigned char mAutoRemoveChannel();
    virtual unsigned char mAutoRemoveSelections();
    virtual iTruth mUpdateRegular(double time);
    virtual iTruth mUpdateAtInterrupt(double time);
    virtual iTruth mDoCommand(tSoundChannelCommand* command);
    virtual unsigned char mUpdateBuffersAndSelections(double time) = 0;
    virtual iTruth mAreWeStillActive();
    virtual iTruth mCleanupSelections();
    virtual unsigned char mUpdateAmountPlayed() = 0;
    virtual void mAddFinishCommand(iTruth param_1);
    // Slots 32 and 95: twStandardSoundChannel::mAddActiveSoundChannel calls them with these arguments.
    virtual unsigned char mAddSoundChannel(tSoundChannelFormat* format, long handle) = 0;
    // Slot 96: twSoundPart::mDuplicateSoundChannel calls it on the new channel with the source
    // channel and the new handle.
    virtual unsigned char mDuplicateSoundChannel(long channel, long handle) = 0;
    virtual iTruth mRemoveSoundChannel();
    // The fill-selection function and the next-selection function (fields 0x170 and 0x174):
    // twStandardSoundChannel::mAddActiveSoundChannel's mangled name gives both function types.
    typedef tSoundSelection* (*tFillSelectionFunction)(unsigned long&, unsigned char, tSoundSelection*&);
    typedef tSoundSelection* (*tSelectionFunction)(unsigned long, long);
    // HYPOTHESIS: slot 98 is mPauseChannel: twStandardSoundChannel's overrides run mPauseChannel,
    // mPlayChannel, mSetFrequency, and mDoCommand calls it with no argument for command type 2.
    virtual iTruth mPauseChannel() = 0;
    virtual unsigned char mPlayChannel() = 0;
    virtual unsigned char mSetFrequency(long frequency) = 0;
    virtual unsigned char mSetPan(long pan) = 0;
    virtual unsigned char mSetVolume(long volume) = 0;
    // Slots 103 and 104: mFadeToStopAndClearNow's fade (state 3) ends in 103, the stop-and-reset fade (state 2) in 104.
    virtual unsigned char mStopAndClearChannel();
    virtual unsigned char mStopAndResetChannel() = 0;
    virtual iTruth mSetChannelPriority(long priority);
    virtual unsigned char mSet3DSoundPosition(tPoint3* position) = 0;
    virtual unsigned char mSet3DSoundOrientation(tPoint3* orientation) = 0;
    virtual unsigned char mSet3DSoundVelocity(tPoint3* velocity) = 0;
    virtual unsigned char mSet3DSoundCones(float angle, long level) = 0;
    virtual unsigned char mSet3DSoundReferenceDistance(double distance) = 0;
    virtual unsigned char mSet3DSoundProfile(t3DSoundProfile* profile) = 0;
    virtual long mGetUserPositionContext();
    virtual void mSetUserPositionContext(long context);
    virtual tUpdateSoundPositionFunction mGetUpdateSoundPositionFunction();
    virtual void mSetUpdateSoundPositionFunction(long function);
    virtual double vfunction117();
    virtual void mSetMillisecondsBetweenUpdates(double milliseconds);
    virtual iTruth mAddGetNextAttachmentFunction(void (*function)(unsigned long, long), long userData, double milliseconds);
    virtual iTruth mFadeToVolume(long volume, double timeToTake);
    virtual iTruth mFadeToStopAndResetNow(double timeToTake);
    virtual iTruth mFadeToStopAndClearNow(double timeToTake);

    // The doubles make the class 8-aligned; tListMemberWithHandle's fields fill 0x4-0xf.
    tSoundChannelFormat field_0x10;
    long field_0x28;
    tChannelAttributes field_0x30;
    long field_0x88, field_0x8c;
    void (*field_0x90)(long, iTruth);
    long field_0x94, field_0x98;
    void (*field_0x9c)(long, long);
    long field_0xa0;
    double field_0xa8, field_0xb0;
    long field_0xb8;
    tSoundCommandList field_0xbc;
    tSoundCommandList field_0xcc;
    tSoundCommandList field_0xdc;
    tSoundCommandList field_0xec;
    long field_0xfc;
    long field_0x100;
    long field_0x104;
    long field_0x108;
    long field_0x10c;
    long field_0x110;
    long field_0x114;
    long field_0x118;
    long fFadeVolume;  // named by mFadeToVolume's message
    double field_0x120;
    double field_0x128;
    double field_0x130;
    // HYPOTHESIS: the get-next-attachment function
    void (*field_0x138)(unsigned long, long);
    long field_0x13c;  // HYPOTHESIS: its user position context
    double field_0x140;
    unsigned char field_0x148;
    long field_0x14c;
    long field_0x150;
    long field_0x154;
    long field_0x158;
    long field_0x15c, field_0x160, field_0x164, field_0x168;
    unsigned char field_0x16c;
    // The fill-selection function (mDoFillSelection calls it) and its user data.
    tFillSelectionFunction field_0x170;
    // HYPOTHESIS: a function that hands the channel its next selection; its name is not recovered.
    tSelectionFunction field_0x174;
    unsigned long field_0x178;
};

// unsorted/fn_00646B70.cpp and unsorted/tSoundChannel.cpp emit the two.
// FUNCTION: STARFLEETOP 0x00646b70
// FUNCTION: STARFLEETOP 0x00646660
inline tSoundChannel::~tSoundChannel() { mSetUpdateMode((eSoundChannelUpdateMode)5); mDone(); }

// HYPOTHESIS: the sound part, bound by name through its part cache (its cache pointer is at
// 0x00c64794). tPart's virtuals fill slots 0-5; the exe's vtable of the class (0x00798cc4) has 114
// slots, and the names of slots 6-113 are those of tgSoundPart's and twSoundPart's functions in
// the same slots of their vtables (0x00798fb0, 0x00798a3c). Slots whose functions have no name
// are numbered vfunction<slot>. Parameters and return types are the ones the callers use; the
// others are not recovered.
class tSoundPart : public tPart
{
public:
    tSoundPart() {}
#ifdef TGSOUND_PART_DESTRUCTORS // MATCH-ONLY: only unsorted/fn_00435318.cpp declares it
    virtual ~tSoundPart() {}
#elif defined(TSOUNDPART_DESTRUCTOR) // MATCH-ONLY: only unsorted/tSoundPart.cpp declares it
    virtual ~tSoundPart();
#endif
    void* scalar_deleting_destructor(unsigned char flags);
    // GenAbstractBinding(tSoundPart) written out: Test_tSoundPart has its own address in the exe.
    static tSoundPart *Search_tSoundPart( void )
    {
        static tSoundPart *partCachePtr = (tSoundPart*) NULL;
        if (partCachePtr) return partCachePtr;
        else
        {
            for( int idx = 0; idx<tPart::fStaticPartActivateCount; idx++)
            {
                tSoundPart *bindResult = dynamic_cast< tSoundPart *>(tPart::fStaticPartActivateList[idx] );
                if (bindResult)
                {
                    tPart::mAddToPartCachePtrList( (tPart**)&partCachePtr );
                    partCachePtr = bindResult;
                    return bindResult;
                }
            }
            throw tPartBindingException();
            return (kFalse);
        }
    };
    static iTruth Test_tSoundPart( void );

    virtual iTruth mInit(tInitSoundPartInfo* info);
    virtual void mDone();
    // The SDK library's symbol for twSoundPart's override gives the signature. tChannelGroup
    // passes an element of its array at +0x20 (mLoad's error text calls them formats).
    virtual long mAddSoundChannel(tSoundChannelFormat* format);
    // The SDK library's symbol for twSoundPart's override gives the signature.
    virtual long mAddActiveSoundChannel(tSoundChannelFormat* format, tSoundChannel::tFillSelectionFunction& fill, tSoundChannel::tSelectionFunction& next, unsigned long userData);
    // The SDK library's symbol gives the signature: long mDuplicateSoundChannel(long).
    virtual long mDuplicateSoundChannel(long channel);
    virtual unsigned char mRemoveSoundChannel(long channel);
    virtual unsigned char mRemoveAllSoundChannels();
    virtual long vfunction13();
    virtual unsigned char mAttachSoundToChannel(long channel, tSoundSelection* selection);
    virtual unsigned char mPlayChannel(long channel);
    virtual unsigned char mPauseChannel(long channel);
    virtual unsigned char mStopAndResetChannel(long channel);
    virtual unsigned char mStopAndClearChannel(long channel);
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mPauseAllChannels();
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mResumeAllChannels();
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mPlayAllChannels();
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mStopAndResetAllChannels();
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mStopAndClearAllChannels();
    virtual void vfunction24();
    // HYPOTHESIS: slot 25 returns a truth, as tgSoundPart's function in this slot reads the byte at 0x12a.
    virtual unsigned char vfunction25();
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetFrequency(long channel, long frequency, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetPan(long channel, long pan, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetVolume(long channel, long volume, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetPriority(long channel, long priority, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetFinishFunction(long channel, void (* const function)(unsigned long, unsigned char), long data, unsigned char immediate);
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetChannelAttributes(long channel, tChannelAttributes* attributes, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSet3DSoundProfile(long channel, t3DSoundProfile* profile, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSet3DSoundPosition(long channel, tPoint3* position, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSet3DSoundOrientation(long channel, tPoint3* orientation, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSet3DSoundVelocity(long channel, tPoint3* velocity, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSet3DSoundCones(long channel, float angle, long level, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSet3DSoundReferenceDistance(long channel, double distance, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mSetGlobalFrequency(float frequency);
    virtual unsigned char mSetGlobalPan(long pan);
    virtual unsigned char mSetGlobalVolume(long volume);
#ifdef TGSOUND_ADJUST_LISTENER_PLAIN	// MATCH-ONLY: in Tiger/tgSound.cpp the parameter moves a stack slot of 0x00650b70
    virtual void mAdjust3DListener();
#else
    virtual unsigned char mAdjust3DListener(t3DListenerProfile* profile);
#endif
    // The SDK library's symbol for twSoundPart's override gives the signature.
    virtual unsigned char mSet3DListener3DPosition(tPoint3* position);
    virtual unsigned char mSet3DListenerOrientation(tPoint3* forward, tPoint3* up);
    virtual unsigned char mSet3DListenerVelocity(tPoint3* velocity);
    virtual unsigned char mSet3DListenerUnitScaleInMeters(double scale);
    virtual eSoundChannelStatus mGetChannelStatus(long channel);
    // The SDK library's symbol for twSoundPart's override gives the signature.
    virtual long mGetHardwareInformation(long info);
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual long mTotalBytesLeftToPlay(long channel);
    // HYPOTHESIS: returns double; tChannelGroup's caller (exe symbol returns double) keeps the result on the FPU stack.
    virtual double mTotalNumberOfSecondsLeftToPlay(long channel);
    // The SDK library's symbol for tgSoundPart's override gives the signature.
    virtual long mNumberOfAttachmentsQueuedUp(long channel);
    virtual long mGetFrequency(long channel);
    virtual long mGetPan(long channel);
    virtual long mGetVolume(long channel);
    virtual tChannelAttributes* mGetChannelAttributes(long channel);
    virtual t3DSoundProfile* mGet3DSoundProfile(long channel);
    virtual tPoint3* mGet3DSoundPosition(long channel); virtual tPoint3* mGet3DSoundOrientation(long channel);
    virtual tPoint3* mGet3DSoundVelocity(long channel);
    virtual double mGet3DSoundReferenceDistance(long channel);
    virtual float mGet3DSoundConeAngleForNoAttenuation(long channel);
    virtual long mGet3DSoundConeAttenuationLevel(long channel);
    virtual long mGetChannelPriority(long channel);
    virtual tSoundChannelFormat* mGetSoundChannelFormat(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeLooping(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeStreaming(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWe3D(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeStatic(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeFixedFrequency(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeARecordingChannel(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mTryToLocateInHardware(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mTryToLocateInSoftware(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeFixedPan(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeFixedVolume(long channel);
    // HYPOTHESIS: takes the channel and returns a truth, as tChannelGroup's caller uses it.
    virtual unsigned char mAreWeAGlobalSound(long channel);
    // HYPOTHESIS: slot 75 returns the global frequency factor; twStandardSoundChannel::mSetFrequency
    // multiplies the channel's frequency by it.
    virtual double vfunction75();
    // HYPOTHESIS: slot 76 returns the global pan, which twStandardSoundChannel::mSetPan adds to the channel's.
    virtual long vfunction76();
    // HYPOTHESIS: slot 77 returns the global volume, the word at 0x54.
    virtual long vfunction77();
    virtual t3DListenerProfile* mGet3DListener();
    virtual tPoint3* mGet3DListener3DPosition(); virtual tPoint3* mGet3DListenerForwardDirection(); virtual tPoint3* mGet3DListenerUpDirection(); virtual tPoint3* mGet3DListenerVelocity();
    virtual double mGet3DListenerUnitScaleInMeters();
    // Slots 84 and 85 are mDump(int) and mDump(); VC6 lays overloads out in reverse
    // declaration order.
    virtual void mDump();
    virtual void mDump(long channel);
    virtual void mUpdate();
    virtual unsigned char mAddUpdateSoundPositionFunction(long channel, void (*function)(unsigned long, long), long data, double interval, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mAddUpdateListenerPositionFunction(void (*function)(unsigned long), long data, double interval);
    virtual unsigned char mAddDelayCommand(long channel, double delay, unsigned char immediate);
    virtual unsigned char vfunction90(long channel, double delay, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mFadeToVolume(long channel, long volume, double timeToTake, unsigned char immediate);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mFadeToStopAndResetNow(long channel, double timeToTake);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mFadeToStopAndClearNow(long channel, double timeToTake);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mPlaySpecialLoop(long channel, long param_2, long param_3, long param_4, long param_5);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mEndSpecialLoop(long channel);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mAddGetNextAttachmentFunction(long channel, void (*function)(unsigned long, long), long data, double interval);
    // The exe's symbol for tgSoundPart's override gives the signature.
    // The exe's symbols for tgSoundPart's overrides give the signatures.
    virtual long mGetNumberCurrentlyPlaying();
    virtual unsigned char mDoWeRetainSelections(long channel);
    virtual unsigned char mWeRetainSelections(long channel);
    virtual unsigned char mWeDoNotRetainSelections(long channel);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mDoWeAutoRemoveChannel(long channel);
    virtual unsigned char mWeAutoRemoveChannel(long channel);
    virtual unsigned char mWeDoNotAutoRemoveChannel(long channel);
    virtual unsigned char mDoWeAutoRemoveSelections(long channel);
    virtual unsigned char mWeAutoRemoveSelections(long channel);
    virtual unsigned char mWeDoNotAutoRemoveSelections(long channel);
    virtual unsigned char mIsChannelActive(long channel);
    virtual void vfunction108(); virtual unsigned char mRemoveRecordChannel(); virtual unsigned char mAttachSoundToRecordChannel(tSoundSelection* selection);
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mRecordChannel();
    // The exe's symbol for tgSoundPart's override gives the signature.
    virtual unsigned char mPauseRecordChannel();
    virtual unsigned char mStopAndClearRecordChannel();
};

// HYPOTHESIS: a part like tClockPart: tPart's virtuals fill slots 0-5 and its fields 0x4-0xb, so
// the vtable pointer is not padded. Its vtable (0x00798fb0) has 139 slots, 0-138; twSoundPart's
// first own virtual is slot 139. It overrides most of tSoundPart's slots; only the ones this part's
// units define are declared again here; mIsReady (slot 2) is 0x0064fbe0.
class tgSoundPart : public tSoundPart
{
public:
    tgSoundPart();
    // Defined in unsorted/fn_00435318.cpp (0x00435318).
    virtual ~tgSoundPart();
    void* scalar_deleting_destructor(unsigned char flags);
#ifdef TGSOUNDPART_FN_0043571B
    void fn_0043571b();    // MATCH-ONLY: only unsorted/tgSoundPart.cpp declares it.
    // MATCH-ONLY: the three below too. HYPOTHESIS: their vtable slots are not known.
    unsigned char fn_00435784(long handle);
    void fn_004357d6(double (*function)());
    double fn_004357a4();
#endif
    virtual iTruth mIsReady();
    virtual void mActivate();
    virtual void mDeactivate();
    virtual iTruth mInit(tInitSoundPartInfo* info);
    virtual void mDone();
    virtual unsigned char mRemoveSoundChannel(long channel);
    virtual unsigned char mRemoveAllSoundChannels();
    virtual unsigned char mAttachSoundToChannel(long channel, tSoundSelection* selection);
    virtual unsigned char mPlayChannel(long channel);
    virtual unsigned char mPauseChannel(long channel);
    virtual unsigned char mStopAndResetChannel(long channel);
    virtual unsigned char mStopAndClearChannel(long channel);
    virtual unsigned char mPauseAllChannels();
    virtual unsigned char mResumeAllChannels();
    virtual unsigned char mPlayAllChannels();
    virtual unsigned char mStopAndResetAllChannels();
    virtual unsigned char mStopAndClearAllChannels();
    virtual unsigned char vfunction25();
    virtual unsigned char mSetFrequency(long channel, long frequency, unsigned char immediate);
    virtual unsigned char mSetPan(long channel, long pan, unsigned char immediate);
    virtual unsigned char mSetVolume(long channel, long volume, unsigned char immediate);
    virtual unsigned char mSetPriority(long channel, long priority, unsigned char immediate);
    virtual unsigned char mSetFinishFunction(long channel, void (* const function)(unsigned long, unsigned char), long data, unsigned char immediate);
    virtual unsigned char mSetChannelAttributes(long channel, tChannelAttributes* attributes, unsigned char immediate);
    virtual void mUpdate();
    virtual unsigned char mAddUpdateSoundPositionFunction(long channel, void (*function)(unsigned long, long), long data, double interval, unsigned char immediate);
    virtual unsigned char mAddUpdateListenerPositionFunction(void (*function)(unsigned long), long data, double interval);
    virtual unsigned char mAddDelayCommand(long channel, double delay, unsigned char immediate);
    virtual unsigned char mFadeToVolume(long channel, long volume, double timeToTake, unsigned char immediate);
    virtual unsigned char mFadeToStopAndResetNow(long channel, double timeToTake);
    virtual unsigned char mFadeToStopAndClearNow(long channel, double timeToTake);
    virtual unsigned char mPlaySpecialLoop(long channel, long param_2, long param_3, long param_4, long param_5);
    virtual unsigned char mEndSpecialLoop(long channel);
    virtual unsigned char mAddGetNextAttachmentFunction(long channel, void (*function)(unsigned long, long), long data, double interval);
    virtual long mGetNumberCurrentlyPlaying();
    virtual unsigned char mDoWeRetainSelections(long channel);
    virtual unsigned char mWeRetainSelections(long channel);
    virtual unsigned char mWeDoNotRetainSelections(long channel);
    virtual unsigned char mDoWeAutoRemoveChannel(long channel);
    virtual unsigned char mWeAutoRemoveChannel(long channel);
    virtual unsigned char mWeDoNotAutoRemoveChannel(long channel);
    virtual unsigned char mDoWeAutoRemoveSelections(long channel);
    virtual unsigned char mWeAutoRemoveSelections(long channel);
    virtual unsigned char mWeDoNotAutoRemoveSelections(long channel);
    virtual unsigned char mIsChannelActive(long channel);
    virtual unsigned char mSetGlobalFrequency(float frequency);
    virtual unsigned char mSetGlobalPan(long pan);
    virtual unsigned char mSetGlobalVolume(long volume);
    // With mSet3DSoundProfile declared alone, mSetNumberOfSoundChannelCommands swaps two stack
    // slots; declaring mSet3DSoundPosition as well, as the original class does, restores them.
    virtual unsigned char mSet3DSoundProfile(long channel, t3DSoundProfile* profile, unsigned char immediate);
    virtual unsigned char mSet3DSoundPosition(long channel, tPoint3* position, unsigned char immediate);
    virtual unsigned char mSet3DSoundOrientation(long channel, tPoint3* orientation, unsigned char immediate);
    virtual unsigned char mSet3DSoundVelocity(long channel, tPoint3* velocity, unsigned char immediate);
    virtual unsigned char mSet3DSoundCones(long channel, float angle, long level, unsigned char immediate);
    virtual unsigned char mSet3DSoundReferenceDistance(long channel, double distance, unsigned char immediate);
    virtual eSoundChannelStatus mGetChannelStatus(long channel);
    virtual long mTotalBytesLeftToPlay(long channel);
    // The SDK library's symbols for these overrides give the signatures. Declaring the first alone
    // makes mSetNumberOfSoundChannelCommands swap two stack slots; with the next two it does not.
    virtual double mTotalNumberOfSecondsLeftToPlay(long channel);
    virtual long mNumberOfAttachmentsQueuedUp(long channel);
    virtual long mGetFrequency(long channel);
    virtual long mGetPan(long channel);
    virtual long mGetVolume(long channel);
    virtual tChannelAttributes* mGetChannelAttributes(long channel);
    // Declaring mGet3DSoundProfile without mGet3DSoundPosition swaps the same two stack slots in
    // mSetNumberOfSoundChannelCommands again.
    virtual t3DSoundProfile* mGet3DSoundProfile(long channel);
    virtual tPoint3* mGet3DSoundPosition(long channel);
    virtual tPoint3* mGet3DSoundOrientation(long channel);
    virtual tPoint3* mGet3DSoundVelocity(long channel);
    virtual double mGet3DSoundReferenceDistance(long channel);
    virtual float mGet3DSoundConeAngleForNoAttenuation(long channel);
    virtual long mGet3DSoundConeAttenuationLevel(long channel);
    virtual long mGetChannelPriority(long channel);
    virtual tSoundChannelFormat* mGetSoundChannelFormat(long channel);
    virtual unsigned char mAreWeLooping(long channel);
    virtual unsigned char mAreWeStreaming(long channel);
    virtual unsigned char mAreWe3D(long channel);
    virtual unsigned char mAreWeStatic(long channel);
    virtual unsigned char mAreWeFixedFrequency(long channel);
    virtual unsigned char mAreWeARecordingChannel(long channel);
    virtual unsigned char mTryToLocateInHardware(long channel);
    virtual unsigned char mTryToLocateInSoftware(long channel);
    virtual unsigned char mAreWeFixedPan(long channel);
    virtual unsigned char mAreWeFixedVolume(long channel);
    virtual unsigned char mAreWeAGlobalSound(long channel);
    virtual long vfunction76();
    virtual long vfunction77();
    virtual t3DListenerProfile* mGet3DListener();
    virtual tPoint3* mGet3DListener3DPosition();
    virtual tPoint3* mGet3DListenerForwardDirection();
    virtual tPoint3* mGet3DListenerUpDirection();
    virtual tPoint3* mGet3DListenerVelocity();
    virtual double mGet3DListenerUnitScaleInMeters();
    virtual void mDump();
    // The SDK library's symbol (?mDump@tgSoundPart@@UAEXJ@Z) gives the parameter type.
    virtual void mDump(long channel);
    // The exe's symbol (?mRemoveRecordChannel@tgSoundPart@@UAEEXZ) gives the return type.
    virtual unsigned char mRemoveRecordChannel();
    // The exe's symbol (?mAttachSoundToRecordChannel@tgSoundPart@@UAEEPAVtSoundSelection@@@Z) gives the signature.
    virtual unsigned char mAttachSoundToRecordChannel(tSoundSelection* selection);
    virtual unsigned char mPauseRecordChannel();
    virtual unsigned char mRecordChannel();
    virtual unsigned char mStopAndClearRecordChannel();
    // HYPOTHESIS: slots 114 and 115 take and release the part between the game and the sound
    // interrupt; xAttemptToGainControl passes the caller's file and line.
    // The exe's symbol gives the parameter types: (char*, long, unsigned char, long).
    virtual iTruth xAttemptToGainControl(char* file, long line, unsigned char a, long b);
    virtual void mReleaseControl();
    // HYPOTHESIS: slot 116 (vtable offset 0x1d0); true while the sound part is inside its
    // interrupt.
    virtual iTruth mAreWeInInterruptMode();
    virtual long vfunction117();
    virtual unsigned char vfunction118();
    virtual void vfunction119();
    virtual void vfunction120();
    virtual void vfunction121();
    virtual void vfunction122();
    virtual void vfunction123(long field);
    // HYPOTHESIS: slot 124 returns the global volume factor; twStandardSoundChannel::mSetVolume
    // multiplies the channel's volume by it.
    virtual double vfunction124();
    virtual double vfunction125();
    virtual unsigned char vfunction90(long channel, double delay, unsigned char immediate);
    virtual void vfunction126();
    virtual void vfunction127();
    virtual long vfunction128();
    virtual tSoundChannelCommand* mGetSoundChannelCommandPtrFromHandle(long handle);
    virtual long mFindAvailableSoundChannelCommandPtrAndReturnAHandle();
    virtual long mSetNumberOfSoundChannelCommands(long count);
    virtual tSoundChannel* mGetSoundChannelPtrFromHandle(long handle);
    virtual long mSetNumberOfSoundChannels(long count);
    virtual long mFindAvailableSoundChannelHandle();
    virtual unsigned char mAddChannelAtHandle(tSoundChannel* channel, long handle);
    virtual void mUpdateAtInterrupt();
    virtual unsigned char mClearOutSoundChannel(long channel);
    virtual long mCreateCommand(eSoundChannelCommand command, void* data1, void* data2);

    fn_0064fd10_Array* field_0xc;
    long field_0x10;
    long field_0x14;
    tSoundChannel** field_0x18; // HYPOTHESIS: the channel table; 0x1c its size, 0x20 its count
    long field_0x1c;
    long field_0x20;
    long field_0x24;
    void (*field_0x28)(unsigned long); // HYPOTHESIS: a callback run with 0x2c when 0x38 seconds have passed since 0x30
    long field_0x2c;
    double field_0x30;
    double field_0x38;
    tSoundChannelList field_0x40;
    long field_0x50;
    long field_0x54;
    double field_0x58;
    float field_0x60;
    long field_0x64;
    t3DListenerProfile field_0x68;
    long field_0xa8;
    tSoundMemoryBlockManager* field_0xac;
    double (*field_0xb0)();
    long field_0xb4;
    double field_0xb8; // HYPOTHESIS: the current time
    double field_0xc0;
    long field_0xc8; // HYPOTHESIS: a reentry count
    tAtomicLock field_0xcc;
    tAtomicLock field_0xf0;
    tSoundTimerResponse field_0x114;
    long field_0x124;
    unsigned char field_0x128;
    // HYPOTHESIS: set while another thread waits for the sound part; mUpdateAtInterrupt stops on it
    // ("Someone is waiting for control!"). The name is ours.
    int8u fSomeoneIsWaitingForControl;
    unsigned char field_0x12a;
#ifdef TGSOUNDPART_MGETGLOBALVOLUME // MATCH-ONLY: only unsorted/fn_006B32F0.cpp declares it
    // HYPOTHESIS: its slot in the vtable is not known; the linker shares its body (0x006b3310).
    virtual long mGetGlobalVolume();
#endif
#ifdef TGSOUNDPART_FN_0043571B
    // MATCH-ONLY: last, so no other slot moves. HYPOTHESIS: its vtable slot is not known.
    virtual void mLoadingNowIsOK(unsigned char value);
#endif
};

extern tgSoundPart* atgSoundPart;

// Size checks (sizes PROVEN: tSoundChannel holds the format at 0x10 and the attributes at 0x30, its next
// field at 0x88; the profile sits at 0x18 inside the attributes). They come last so that no type
// declared before the classes that use them moves in the compiler's type table.
typedef char tSoundChannelFormat_size_is_0x18[sizeof(tSoundChannelFormat) == 0x18 ? 1 : -1];
typedef char t3DSoundProfile_size_is_0x40[sizeof(t3DSoundProfile) == 0x40 ? 1 : -1];
typedef char tChannelAttributes_size_is_0x58[sizeof(tChannelAttributes) == 0x58 ? 1 : -1];

class fn_ChannelSlot;

// A group of sound channels that play together. The exe's vtable (0x007b7454) gives the order of
// the virtuals. It comes after the size checks for the reason they give.
class tChannelGroup
{
public:
    virtual void mAddOwner();
    virtual void mRemoveOwner();
    virtual unsigned char mAttachSoundToChannel(unsigned long param_1, tSoundSelection *param_2, long param_3);
    virtual unsigned char mAttachFileToChannel(unsigned long param_1, long param_2);
    virtual unsigned char mAttachFileToBaseGroup(long param_1);
    virtual unsigned char mKillRetainedMode();
    virtual unsigned char mClearAttachments();
    virtual unsigned char mPlayChannel(unsigned long param_1, long param_2);
    virtual unsigned char mPauseChannel(unsigned long param_1, long param_2);
    virtual unsigned char mStopAndResetChannel(unsigned long param_1, long param_2);
    virtual unsigned char mStopAndClearChannel(unsigned long param_1, long param_2);
    virtual unsigned char mSetFrequency(unsigned long param_1, long param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSetPan(unsigned long param_1, long param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSetVolume(unsigned long param_1, long param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSetPriority(unsigned long param_1, long param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSetFinishFunction(unsigned long param_1, void (* const param_2)(unsigned long, unsigned char), long param_3, long param_4, unsigned char param_5);
    virtual unsigned char mSetChannelAttributes(unsigned long param_1, tChannelAttributes *param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSet3DSoundProfile(unsigned long param_1, t3DSoundProfile *param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSet3DSoundPosition(unsigned long param_1, tPoint3 *param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSet3DSoundOrientation(unsigned long param_1, tPoint3 *param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSet3DSoundVelocity(unsigned long param_1, tPoint3 *param_2, long param_3, unsigned char param_4);
    virtual unsigned char mSet3DSoundCones(unsigned long param_1, float param_2, long param_3, long param_4, unsigned char param_5);
    virtual unsigned char mSet3DSoundReferenceDistance(unsigned long param_1, double param_2, long param_3, unsigned char param_4);
    virtual long mGetFrequency(unsigned long param_1, long param_2);
    virtual long mGetPan(unsigned long param_1, long param_2);
    virtual long mGetVolume(unsigned long param_1, long param_2);
    virtual tChannelAttributes *mGetChannelAttributes(unsigned long param_1, long param_2);
    virtual t3DSoundProfile *mGet3DSoundProfile(unsigned long param_1, long param_2);
    virtual tPoint3 *mGet3DSoundPosition(unsigned long param_1, long param_2);
    virtual tPoint3 *mGet3DSoundOrientation(unsigned long param_1, long param_2);
    virtual tPoint3 *mGet3DSoundVelocity(unsigned long param_1, long param_2);
    virtual double mGet3DSoundReferenceDistance(unsigned long param_1, long param_2);
    virtual float mGet3DSoundConeAngleForNoAttenuation(unsigned long param_1, long param_2);
    virtual long mGet3DSoundConeAttenuationLevel(unsigned long param_1, long param_2);
    virtual long mGetChannelPriority(unsigned long param_1, long param_2);
    virtual eSoundChannelStatus mGetChannelStatus(unsigned long param_1, long param_2);
    virtual long mTotalBytesLeftToPlay(unsigned long param_1, long param_2);
    virtual double mTotalNumberOfSecondsLeftToPlay(unsigned long param_1, long param_2);
    virtual long mNumberOfAttachmentsQueuedUp(unsigned long param_1, long param_2);
    virtual tSoundChannelFormat *mGetSoundChannelFormat(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeLooping(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeStreaming(unsigned long param_1, long param_2);
    virtual unsigned char mAreWe3D(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeStatic(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeFixedFrequency(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeARecordingChannel(unsigned long param_1, long param_2);
    virtual unsigned char mTryToLocateInHardware(unsigned long param_1, long param_2);
    virtual unsigned char mTryToLocateInSoftware(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeFixedPan(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeFixedVolume(unsigned long param_1, long param_2);
    virtual unsigned char mAreWeAGlobalSound(unsigned long param_1, long param_2);
    virtual unsigned char mDoWeRetainSelections(unsigned long param_1, long param_2);
    // VC6 lays overloads out in reverse: mDump() is slot 52 and the other slot 53.
    virtual void mDump(unsigned long param_1, long param_2);
    virtual void mDump();
    virtual unsigned char mAddUpdateSoundPositionFunction(unsigned long param_1, void (*param_2)(unsigned long, long), long param_3, double param_4, long param_5, unsigned char param_6);
    virtual unsigned char mAddDelayCommand(unsigned long param_1, double param_2, long param_3, unsigned char param_4);
    virtual unsigned char mFadeToVolume(unsigned long param_1, long param_2, double param_3, long param_4, unsigned char param_5);
    virtual unsigned char mFadeToStopAndResetNow(unsigned long param_1, double param_2, long param_3);
    virtual unsigned char mFadeToStopAndClearNow(unsigned long param_1, double param_2, long param_3);
    virtual unsigned char mPlaySpecialLoop(unsigned long param_1, long param_2, long param_3, long param_4, long param_5, long param_6);
    virtual unsigned char mEndSpecialLoop(unsigned long param_1, long param_2);
    virtual unsigned char mAddGetNextAttachmentFunction(unsigned long param_1, void (*param_2)(unsigned long, long), long param_3, double param_4, long param_5);
    inline long mGetIndex(unsigned long param_1, long param_2);
    ~tChannelGroup(); // HYPOTHESIS: not virtual; tSafeArray's destructor inlines it with a direct mClose call
    void mClose();
    void mUnload(long param_1);
    void mLoad(long param_1);
    inline long mGetChannelNumberFromIndex(long param_1);
    long mAddDuplicate(unsigned long param_1);
    long mGetAvailableChannel(unsigned long param_1);
    long pad_04;
    long field_08; // fDepth, per the dump text; HYPOTHESIS: number of channels
    long pad_0c;
    long field_10; // HYPOTHESIS: duplicate count; mAddDuplicate clears it
    long field_14; // fLinkDepth, per the dump text; HYPOTHESIS: stride between channel numbers
    iTruth field_18; // fStopIfChannelIsNeeded, per the dump text
    fn_ChannelSlot *field_1c; // fChannelInfos, per the dump text
    fn_ChannelLink *field_20; // HYPOTHESIS: one entry per link
    long field_24; // fNumberOfOwners, per the dump text
};

#endif
