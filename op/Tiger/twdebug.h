//	twdebug.h
//
//	twDebugPart, the Win32 debug output part, and the interface of its output targets.
//
#if !defined( twdebug_h )
#define twdebug_h

#include "Tiger/tsay.h"	// carries tdebug.h's tDebugPart under its guard

// HYPOTHESIS: twDebugPart and its targets stood in Twdebug.cpp; the name of the original's header is not known.
// Member names below fUnk* are not known from the exe or the SDK; offsets are from the
// constructor at 0x00628f30.
#define	kLogFileTargetCountMax	16

class	twDebugPart: public tDebugPart
{
public:
	class	tDbgTarget
	{
	public:
		virtual			~tDbgTarget	( void );
		virtual	void	mPuts		( const char *str ) = 0;
	};

								twDebugPart		( void );
	virtual						~twDebugPart	( void );

	virtual	iTruth	mIsValid	( void );
	virtual	iTruth	mIsReady	( void );
	virtual	void	mActivate	( void );
	virtual	void	mDeactivate	( void );

	virtual void	mSendLine(const char *str, const int32u kTargets=kDefault);
	virtual int32u	mCreateLogFileTarget(
						const char	*filename,
						iTruth		bAppend	= kFalse,
						iTruth		bCreateIfNecessary = kTrue);
	virtual void	mCloseLogFileTarget(const char *filename);
	virtual void	mCloseLogFileTarget(const int32u kTargetID);

protected:
	// HYPOTHESIS: the window target reaches fWindowTarget from its window procedure thunk.
	friend	class	tWinDbg;
	// HYPOTHESIS: the COM port target reads the port number and baud rate when it opens.
	friend	class	tWinComPort;

	void	mGetConfiguration	( void );

	static	tDbgTarget	*fWindowTarget;
	static	int			fComPortNumber;
	static	int			fComPortBaud;

	tDbgTarget	*fMonoTarget;										// +0x0c
	tDbgTarget	*fComPortTarget;									// +0x10
	tDbgTarget	*fLogFileTargets[ kLogFileTargetCountMax ];			// +0x14
	int32u		fUnk54;												// +0x54
	int32u		fUnk58;												// +0x58
	iTruth		fUnk5c;												// +0x5c
};

// MATCH-ONLY: the class's own empty inline destructor, written out of the class so that the
// deleting destructor can carry its claim.
// FUNCTION: STARFLEETOP 0x0062aa10
inline twDebugPart::tDbgTarget::~tDbgTarget( void )
{
}

// The last member ends at +0x60.
typedef char twDebugPart_size_is_0x60[ sizeof( twDebugPart ) == 0x60 ? 1 : -1 ];
typedef char twDebugPart_tDbgTarget_size_is_0x4[ sizeof( twDebugPart::tDbgTarget ) == 0x4 ? 1 : -1 ];

#endif
