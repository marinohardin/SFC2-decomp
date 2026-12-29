//	tsay.h: tSay, named and levelled debug output through the debug part.

#ifndef tsay_h
#define tsay_h

// The original includes tbasic.h and tdebug.h here; tdebug.h includes tpart.h, which carries the
// tbasic.h declarations this unit needs.
#include "Tiger/tpart.h"

// The original includes tdebug.h here. The unit map has no place for a header without a unit of
// its own yet, so the declarations this unit needs from it are kept here under its guard.
#ifndef	tdebug_h
#define	tdebug_h

class	tDebugPart: public tPart
{
protected:
	static	tDebugPart	*fTheDebugPart;

public:
	tDebugPart()			{	fTheDebugPart = this;	}
#ifdef TDEBUGPART_OWN_UNIT	// MATCH-ONLY: unsorted/tDebugPart.cpp; other units' code must not change
	virtual	~tDebugPart();	// defined below
#else
	virtual	~tDebugPart()	{	};
#endif
	// MATCH-ONLY: the compiler's deleting destructor (0x0062a9f0), written out as a member.
	void* scalar_deleting_destructor(unsigned char flags);

	// GenAbstractBinding( tDebugPart ) written out: Test_tDebugPart has its own address in the exe.
	static tDebugPart *Search_tDebugPart( void );
	static iTruth Test_tDebugPart( void );

	enum
	{
		kDefault	= 0x0001,
		kDebugger	= 0x0002,
		kComPort	= 0x0004,
		kWindow		= 0x0008,
		k2ndMonitor	= 0x0010,
		kMonoMonitor= 0x0020,

			_kPredefinedMax,
			_kPredefinedMask	= (_kPredefinedMax-1) | (_kPredefinedMax-2)
	};

	virtual void	mSendLine(const char *str, const int32u kTargets=kDefault)	= 0;

	virtual int32u	mCreateLogFileTarget(
						const char	*filename,
						iTruth		bAppend	= kFalse,
						iTruth		bCreateIfNecessary = kTrue)					= 0;

	virtual void	mCloseLogFileTarget(const char *filename)					= 0;
	virtual void	mCloseLogFileTarget(const int32u kTargetID)					= 0;

	static void mSendLineAlways(const char *str, const int32u kTargets=kDefault)
	{
		if (fTheDebugPart)
		{
			fTheDebugPart->mSendLine(str,kTargets);
		}
	}

	static	tDebugPart	*mGet(void)
	{
		return( fTheDebugPart );
	}
};

// FUNCTION: STARFLEETOP 0x004e824a
inline tDebugPart *tDebugPart::Search_tDebugPart( void )
{
	static	tDebugPart	*partCachePtr = (tDebugPart*) NULL;
	if (partCachePtr)	return	partCachePtr;
	else
	{
		for( int idx = 0; idx<tPart::fStaticPartActivateCount; idx++)
		{
			tDebugPart	*bindResult = dynamic_cast< tDebugPart *>(tPart::fStaticPartActivateList[idx] );
			if (bindResult)
			{
				tPart::mAddToPartCachePtrList( (tPart**)&partCachePtr );
				partCachePtr = bindResult;
				return bindResult;
			}
		}
		throw	tPartBindingException();
		return (kFalse);
	}
}

#define	aDebugPart	(BindPart(tDebugPart))

#ifdef TDEBUGPART_OWN_UNIT
// MATCH-ONLY: the class's own empty destructor, out of the class for the claim.
// FUNCTION: STARFLEETOP 0x0062a9e0
inline tDebugPart::~tDebugPart()
{
}
#endif

#endif	// #ifndef tdebug_h

class tSay
{
private:
	struct tMasterControl
	{
		int		fNumberActiveInstances;
		iTruth	fOnceOnly;
		iTruth	fOnOff;
		iTruth	fNamesOnOff;
		iTruth	fLevelOnOff;

		inline tMasterControl()
		{
			fNumberActiveInstances 	= 0;
			fOnceOnly				= kTrue;
			fOnOff 					= kTrue;
			fNamesOnOff				= kTrue;
			fLevelOnOff				= kTrue;
		}
	};

private:
	static tMasterControl 	fMasterControl;

	enum	{	kMaxUserName = 80	};
	char	fUserName[kMaxUserName];
	int		fLevel;
	char	fIndentChar;
	int		fIndentAmount;
	int		fSkipRate;
	int		fSkipCntr;
	int32u	fTargets;
	int32u	fLogFileTarget;
	iTruth	fOnOff;

protected:
	void	mHandleOutput(const int kLevel, const char *stringMessage);

public:
	tSay(const char *userName=NULL, const int32u kTargetID=tDebugPart::kDebugger);
	virtual ~tSay();

	static	void mSetMasterOnOff(const iTruth bOnOff);
	static	void mSetShowNamesOnOff(const iTruth bOnOff);
	static	void mSetShowLevelsOnOff(const iTruth bOnOff);

	void	mSetOnOff(const iTruth bOnOff);
	void	mSetLevel(const int kLevel);

	void	mSetIndentChar(const char c);
	void	mSetIndent(const int kIndent);
	int		mIncrementIndent(const int kAmount);

	void	mSetSkipRate(const int kSkipRate);

	void	mEnableTarget(const int32u kTargetID);
	void	mDisableTarget(const int32u kTargetID);

	iTruth	mSetLogFile(const char *name);
	iTruth	mCloseLogFile(void);

	void	mJustSayIt(const char *format,...);
	void	mSay(const char *format,...);
	void	mSay(const int kLevel, const char *format,...);
};

extern tSay	_gGlobalSay;

#endif	// #ifndef tsay_h
