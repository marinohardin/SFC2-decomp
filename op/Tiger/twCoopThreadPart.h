//	twCoopThreadPart.h: twCoopThreadPart, the Windows cooperative thread part.
// Evidence:  RTTI (base tCoopThreadPart), vftable 0x007989ac; twthread.cpp defines it.

#ifndef twCoopThreadPart_h
#define twCoopThreadPart_h

#include "Tiger/tgthread.h"

class twCoopThreadPart : public tCoopThreadPart
{
	public:
		// HYPOTHESIS: the original may have left this implicit.
		twCoopThreadPart( void );
		void* scalar_deleting_destructor( unsigned char flags );
		void fn_00435132( void );
		virtual void mCoopRun( tNativeThread* thread );
		// HYPOTHESIS: the tail of mCoopRun after its catch( ... ), built on its own until mCoopRun
		// is scored as a whole; see twthread.cpp.

	protected:
		virtual void mDoDelThread( class tClientThread* thread );
	private:
		virtual tNativeThread* mNewMainThread( void );
		virtual tNativeThread* mNewNativeThread( class tClientThread* thread, long freq );
		virtual void mDelNativeThread( tNativeThread* thread );
};

// HYPOTHESIS: the class adds no member to tCoopThreadPart (0x1c88 bytes); its functions read only
// the base's.
typedef char twCoopThreadPart_size_is_0x1c88[ sizeof( twCoopThreadPart ) == 0x1c88 ? 1 : -1 ];

#endif	// twCoopThreadPart_h
