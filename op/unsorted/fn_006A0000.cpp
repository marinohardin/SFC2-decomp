#include <ctype.h>
#include <string.h>

#define tFrameTimer_CONSTRUCTOR
#include "Tiger/tZipInfoMgr.h"
#include "Tiger/tclock.h"
#include "unsorted/fn_00c7c120_Object.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tSFCTexMgr.h"
#include "unsorted/tTexMgrBmp.h"

// FUNCTION: STARFLEETOP 0x006a0490
tTexMgr::tTexMgr(int param_1)
{
    m4004 = param_1;
    m4000 = fList;
    fList = this;
    memset(m0000, 0, sizeof(m0000));
    m4008 = 0;
}

// FUNCTION: STARFLEETOP 0x006a04d0
tTexMgr::~tTexMgr()
{
	for ( int i = 0; i < 0x1000; i++ )
	{
		if ( m0000[i] )
		{
			delete m0000[i];
			m0000[i] = 0;
		}
	}
	if ( m4008 )
	{
		m4008->mDone();
		delete m4008;
		m4008 = 0;
	}

	tTexMgr	*prev = 0;

	for ( tTexMgr *p = fList; p; p = p->m4000 )
	{
		if ( p == this )
		{
			if ( prev )
				prev->m4000 = m4000;
			else
				fList = m4000;
			break;
		}
		prev = p;
	}
}

// MATCH-ONLY: mDone (0x006a0770) is written out three times, as in the destructor: the original
// expands it in place here, and the profile inlines only what is marked so.
// FUNCTION: STARFLEETOP 0x006a0570
unsigned char tTexMgr::mInit( const char *zipName )
{
	int	i;

	for ( i = 0; i < 0x1000; i++ )
	{
		if ( m0000[i] )
		{
			delete m0000[i];
			m0000[i] = 0;
		}
	}
	if ( m4008 )
	{
		m4008->mDone();
		delete m4008;
		m4008 = 0;
	}

	if ( zipName )
	{
		m4008 = new tZipInfoMgr;
		if ( !m4008 )
		{
			for ( i = 0; i < 0x1000; i++ )
			{
				if ( m0000[i] )
				{
					delete m0000[i];
					m0000[i] = 0;
				}
			}
			if ( m4008 )
			{
				m4008->mDone();
				delete m4008;
				m4008 = 0;
			}
			return 0;
		}
		if ( !m4008->mInit( zipName ) )
		{
			delete m4008;
			m4008 = 0;
		}
	}
	else
		m4008 = 0;

	for ( int slot = 0; slot < 0x1000; slot++ )
	{
		m0000[slot] = new tTexMgrBmp( m4008 );
		if ( !m0000[slot] )
		{
			for ( i = 0; i < 0x1000; i++ )
			{
				if ( m0000[i] )
				{
					delete m0000[i];
					m0000[i] = 0;
				}
			}
			if ( m4008 )
			{
				m4008->mDone();
				delete m4008;
				m4008 = 0;
			}
			return 0;
		}
	}
	return 1;
}

// MATCH-ONLY: the base's destructor, defined here as in unsorted/tTexBmpZip.h, where the game's copy
// (0x004b6637) is claimed; tTexMgrBmp's implicit one expands it.
inline tTexBmp::~tTexBmp()
{
	mDone();
}

// Slot 5 of tTexMgrBmp's vftable (0x007b9138), the only caller of the destructor below.
// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x006a0740
tTexMgrBmp *tTexMgrBmp::fn_006a0740( unsigned int flags )
{
	this->tTexMgrBmp::~tTexMgrBmp();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x006a0760 ??1tTexMgrBmp@@UAE@XZ

// FUNCTION: STARFLEETOP 0x006a0770
void tTexMgr::mDone()
{
	for ( int i = 0; i < 0x1000; i++ )
	{
		if ( m0000[i] )
		{
			delete m0000[i];
			m0000[i] = 0;
		}
	}
	if ( m4008 )
	{
		m4008->mDone();
		delete m4008;
		m4008 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x006a07d0
int tTexMgr::mNewTexBmp(const char *name)
{
    if (name && *name)
    {
        int i;
        for (i = 0; i < 0x1000; i++)
        {
            tTexMgrBmp* bmp = m0000[i];
            if (bmp)
            {
                const unsigned char* b = (const unsigned char*)name;
                const unsigned char* a = (const unsigned char*)bmp->field_08;
                int ca;
                int cb;
                do
                {
                    ca = tolower(*a++);
                    cb = tolower(*b++);
                } while (ca && ca == cb);
                int diff = ca - cb;
                if (diff == 0)
                {
                    bmp->field_144++;
                    return i + 1;
                }
            }
        }
        for (i = 0; i < 0x1000; i++)
        {
            tTexMgrBmp* bmp = m0000[i];
            if (bmp && bmp->field_144 == 0)
            {
                if (bmp->mInit(name))
                {
                    bmp->field_144++;
                    return i + 1;
                }
                return 0;
            }
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x006a08e0
void tTexMgr::mDeleteTexBmp(int handle)
{
    int index = handle - 1;
    if (index >= 0 && index < 0x1000)
    {
        tTexMgrBmp* bmp = m0000[index];
        if (bmp && bmp->field_144)
        {
            if (--bmp->field_144 == 0)
                bmp->mDone();
        }
    }
}

// FUNCTION: STARFLEETOP 0x006a0920
tTexBmp* tTexMgr::mIDToTexBmp(int handle)
{
    int index = handle - 1;
    if (index >= 0 && index < 0x1000)
    {
        tTexMgrBmp* bmp = m0000[index];
        if (bmp && bmp->field_144)
            return bmp;
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x006a0950
tFrameTimer g_00c7c120;

// HYPOTHESIS: an inlined helper with no address of its own; the name is descriptive. mPause's
// second part lookup keeps its exception temporary in a stack slot of its own, which the same
// statements written directly in mPause do not give.
inline double UpdateRunningTime(tFrameTimer *timer)
{
    if (timer->field_10 == 0.0)
        timer->field_10 = aClockPart->mGetMicroseconds();
    double now = aClockPart->mGetMicroseconds();
    double elapsed = now - timer->field_10;
    timer->field_10 = now;
    timer->field_18 += elapsed;
    return timer->field_18;
}

// FUNCTION: STARFLEETOP 0x006a09d0
void tFrameTimer::mPause(unsigned char param_1)
{
    if (param_1)
    {
        if (field_00 == 0)
        {
            field_08 = UpdateRunningTime(this);
        }
        field_00++;
    }
    else
    {
        if (--field_00 == 0)
        {
            field_10 = aClockPart->mGetMicroseconds();
            field_18 = field_08;
        }
    }
}

// Microseconds to seconds. A named constant: the original reads it from 0x007b9158 for each
// product, where a literal would be folded with the 0.1 in mNewFrame.
static const double g_007b9158 = 0.000001;

// FUNCTION: STARFLEETOP 0x006a0bb0
void tFrameTimer::mNewFrame()
{
    if (field_00 == 0)
    {
        double prevTick = field_28;
        field_28 = UpdateRunningTime(this);
        double tick = field_28;
        field_30 = g_007b9158 * tick;
        float tenth = (tick - prevTick) * g_007b9158 * 0.1;
        field_3c = field_3c - field_40[field_68] + tenth;
        field_40[field_68] = tenth;
        if (++field_68 >= 10)
            field_68 = 0;
        field_20++;
        field_38 = 1.0f / field_3c;
    }
}

// FUNCTION: STARFLEETOP 0x006a0d50
double tFrameTimer::mGetTick()
{
    if (field_00)
        return field_08;
    if (field_10 == 0.0)
        field_10 = aClockPart->mGetMicroseconds();
    double now = aClockPart->mGetMicroseconds();
    double elapsed = now - field_10;
    field_10 = now;
    field_18 += elapsed;
    return field_18;
}

// FUNCTION: STARFLEETOP 0x006a0e90
inline void tGLPixFmt::tComponent::mSetMask( unsigned long mask )
{
	if ( mask != 0 )
	{
		field_0000 = mask;
		field_0008 = 0;
		while ( ( mask & 1 ) == 0 )
		{
			mask >>= 1;
			field_0008++;
		}
		int bits = 0;
		while ( mask & 1 )
		{
			mask >>= 1;
			bits++;
		}
		field_0004 = 8 - bits;
	}
	else
	{
		field_0000 = 0;
		field_0004 = 8;
		field_0008 = 0;
	}
}

// MATCH-ONLY: a second copy of mDeterminePixFmtID (0x006a1230, tGLPixFmt_006A1160.cpp), which the
// original expands in place inside mSetFormatRGB. The profile inlines only what is marked so,
// and a member that forwards to this helper does not compile to the original's registers.
static inline tGLPixFmt::ePixFmtID DeterminePixFmtID( unsigned long param_1, unsigned long param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 )
{
	if ( param_2 == 0 || param_3 == 0 || param_4 == 0 || param_1 == 0 )
		return (tGLPixFmt::ePixFmtID)( param_1 == 8 );

	for ( int i = 0; i < 8; i++ )
	{
		const tPixFmtEntry& entry = g_00884758[i];
		if ( param_1 == entry.bpp && entry.r == param_2 && entry.g == param_3 && entry.b == param_4 && entry.a == param_5 )
			return entry.id;
	}
	return (tGLPixFmt::ePixFmtID)10;
}

// FUNCTION: STARFLEETOP 0x006a0ee0
tGLPixFmt::tGLPixFmt( ePixFmtID id )
{
	for ( int i = 0; i < 8; i++ )
	{
		const tPixFmtEntry& entry = g_00884758[i];
		if ( entry.id == id )
		{
			mSetFormatRGB( entry.bpp, entry.r, entry.g, entry.b, entry.a );
			return;
		}
	}
	if ( id == 1 )
	{
		field_0034 = (ePixFmtID)1;
		field_0038 = 8;
		field_0004[0].mSetMask( 0 );
		field_0004[1].mSetMask( 0 );
		field_0004[2].mSetMask( 0 );
		field_0004[3].mSetMask( 0 );
	}
	else
	{
		mSetFormatRGB( 0, 0, 0, 0, 0 );
	}
}

// FUNCTION: STARFLEETOP 0x006a0f90
unsigned char tGLPixFmt::mSetFormatRGB( unsigned long param_1, unsigned long param_2, unsigned long param_3, unsigned long param_4, unsigned long param_5 )
{
	field_0034 = DeterminePixFmtID( param_1, param_2, param_3, param_4, param_5 );
	if ( field_0034 != 0 )
	{
		field_0038 = param_1;
		field_0004[0].mSetMask( param_2 );
		field_0004[1].mSetMask( param_3 );
		field_0004[2].mSetMask( param_4 );
		field_0004[3].mSetMask( param_5 );
		return 1;
	}

	field_0038 = 0;
	field_0004[0].mSetMask( 0 );
	field_0004[1].mSetMask( 0 );
	field_0004[2].mSetMask( 0 );
	field_0004[3].mSetMask( 0 );
	return 0;
}
