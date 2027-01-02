// Tiger/tAudioFile.cpp

#include "Tiger/tAudioFile.h"

// HYPOTHESIS: tMemoryPart is declared with its binding (claimed at 0x004133d3) in another unit;
// unsorted/tMemoryPart.h, which unsorted/tSafeArray.h includes, restates it for the Tiger units:
// slot 8 (offset 0x20) reallocates a block, slot 10 (offset 0x28) frees one.
#include "unsorted/tMemoryPart.h"

// MATCH-ONLY: included by its bare name so that its __FILE__ is short enough for the harness to
// pair with the original's build path; the other includes are paths from the op/ root.
#include "tindexedarray.h"
#include "Tiger/tsound_fileio.h"
#include "Tiger/tclock.h"

#include "unsorted/tBasicAudioFile.h"






















































template <class T>
inline T *tSafeArray<T>::fn_Get(unsigned long aHandle)
{
    unsigned long index = aHandle & 0xffff;
    if (index < (unsigned long) f10 && (short) (aHandle >> 16) == ((short *) f08)[index])
        return ((T **) f04)[index];
    return 0;
}

template <class T>
inline void tSafeArray<T>::fn_Remove(unsigned long aHandle)
{
    if (fn_Get(aHandle))
    {
        delete ((T **) f04)[aHandle & 0xffff];
        ((T **) f04)[aHandle & 0xffff] = 0;
        f0c--;
    }
}

template <class T>
inline tSafeArray<T>::~tSafeArray()
{
    mDeleteAll();
}

template <class T>
inline tStandardMemoryArray<T>::~tStandardMemoryArray()
{
    if (field_08)
    {
        BindPart(tMemoryPart)->vfunction10(field_08);
        field_08 = NULL;
    }
    if (field_28)
    {
        BindPart(tMemoryPart)->vfunction10(field_28);
        field_28 = NULL;
    }
    field_0c = 0;
    field_10 = 0;
}

// FUNCTION: STARFLEETOP 0x00657770
tAudioFileInfoPart::tAudioFileInfoPart()
{
    // field_0c's inlined constructor clears +0x28.
    field_2c = 0;
}

// FUNCTION: STARFLEETOP 0x006577b0
// FUNCTION: STARFLEETOP 0x006577d0
tAudioFileInfoPart::~tAudioFileInfoPart()
{
}

// tAudioFileInfoPart's mIsReady (slot 2 of its vtable, 0x007b73ec). It waits for the memory part
// (Test_ at 0x0064fc00, see Tiger/tgSound.cpp).
//





// FUNCTION: STARFLEETOP 0x00657970
iTruth tAudioFileInfoPart::mIsReady()
{
    if (TestPart(tMemoryPart) == kTrue)
        return kTrue;
    return kFalse;
}

// HYPOTHESIS: a 16-byte item of the asynchronous read list; its fields are not recovered.
struct tAsynchReadInfo
{
    long field_00;
    long field_04;
    long field_08;
    long field_0c;
};

// FUNCTION: STARFLEETOP 0x00657980
void tAudioFileInfoPart::mActivate()
{
    _InitSoundFileIO();
    field_2c = new tStandardMemoryArray<tAsynchReadInfo>(0x80);
}

// FUNCTION: STARFLEETOP 0x00657b60
void tAudioFileInfoPart::mDeactivate()
{
    field_0c.mDeleteAll();
    if (field_2c)
    {
        delete field_2c;
        field_2c = 0;
    }
    _DoneSoundFileIO();
}

// FUNCTION: STARFLEETOP 0x00657cf0
unsigned char tAudioFileInfoPart::vfn_48(long param_1, long param_2, long param_3)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_94(param_2, param_3);
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657d20
long tAudioFileInfoPart::mGetNumberOfSamples(unsigned long param_1)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_98();
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657d40
long tAudioFileInfoPart::mGetNumberOfSelectionPerSound(unsigned long param_1)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_9c();
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657d60
long tAudioFileInfoPart::mGetTotalSizeInBytes(unsigned long param_1)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_a4();
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657d80
long tAudioFileInfoPart::mGetTotalDataSizeInBytes(unsigned long param_1)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_a8();
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657da0
long tAudioFileInfoPart::mGetDepth(unsigned long param_1)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_ac();
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657dc0
long tAudioFileInfoPart::mGetLinkDepth(unsigned long param_1)
{
    tBasicAudioFile *file = mGetBasicAudioFile(param_1);
    if (file)
        return file->vfn_b0();
    return 0;
}

// FUNCTION: STARFLEETOP 0x00657de0
unsigned long tAudioFileInfoPart::mAddSoundFile(tBasicAudioFile &aFile)
{
    unsigned long handle = field_0c.fn_Add(&aFile);
    aFile.vfn_b8(handle);
    return handle;
}

// FUNCTION: STARFLEETOP 0x00658070
void tAudioFileInfoPart::mDeleteSoundFile(unsigned long param_1)
{
    field_0c.fn_Remove(param_1);
}

// FUNCTION: STARFLEETOP 0x006580c0
long tAudioFileInfoPart::mGetNewAsynchReadInfo(unsigned long param_1, long param_2)
{
    long index = field_2c->fn_New();
    tAsynchReadInfo *info = field_2c->fn_Get(index);
    info->field_00 = param_2;
    info->field_04 = param_1;
    *(double *) &info->field_08 = aClockPart->mGetMicroseconds();
    return index;
}

// FUNCTION: STARFLEETOP 0x00658290
tAsynchReadInfo *tAudioFileInfoPart::mGetAsynchReadInfo(long param_1)
{
    return field_2c->fn_Get(param_1);
}

// HYPOTHESIS: statistics of the asynchronous read times (0x00c66968 count, 0x00c66970 longest,
// 0x00c669c0 total, 0x00c669c8 average); their names are not recovered.
static long g_00c66968;
static double g_00c66970;
static double g_00c669c0;
static double g_00c669c8;

// FUNCTION: STARFLEETOP 0x006582c0
void tAudioFileInfoPart::mFreeAsynchReadInfo(long param_1)
{
    tAsynchReadInfo *info = mGetAsynchReadInfo(param_1);
    double elapsed = aClockPart->mGetMicroseconds() - *(double *) &info->field_08;
    if (elapsed > g_00c66970)
        g_00c66970 = elapsed;
    g_00c66968++;
    g_00c669c0 += elapsed;
    g_00c669c8 = g_00c669c0 / g_00c66968;
    field_2c->fn_Free(param_1);
}

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a global tMatrix at 0x00c66978, from the call to mIdentity and the flag stored at
// +0x41; its name is not known.
// FUNCTION: STARFLEETOP 0x00658500
tMatrix g_00c66978;

// The deleting destructors of the two array templates, emitted with their vtables here.
// FUNCTION: STARFLEETOP 0x00658520 ??_G?$tSafeArray@VtBasicAudioFile@@@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x006586b0 ??_G?$tStandardMemoryArray@UtAsynchReadInfo@@@@UAEPAXI@Z
