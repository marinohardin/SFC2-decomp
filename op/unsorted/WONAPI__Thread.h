//	WONAPI__Thread.h: the event and the thread that the library's socket and timer threads share.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__Thread_h
#define WONAPI__Thread_h 1

#include <windows.h>

// Names from the exe's RTTI. HYPOTHESIS: the members and their names.
namespace WONAPI { class Event
	{
	public:
		Event() { m_handle = ::CreateEventA( 0, FALSE, FALSE, 0 ); }
		virtual ~Event();

		HANDLE m_handle;
	};
}

// The deleting destructor is slot 1: SocketThreadEx's vftable (0x007b9db0) has 0x006d27e0 and
// 0x006d24d0 on either side of it, and 0x006e26f0 calls slot 1 with 1.
// HYPOTHESIS: the byte is set while no thread is to run. The names of the virtual functions are not
// known; nor are those of the inline start and stop.
namespace WONAPI { class Thread
	{
	public:
		Thread();	// 0x006d1e00
		virtual void fn_vfunction0();
		virtual ~Thread();
		virtual void fn_vfunction2();

		void fn_start();
		void fn_stop();
		void fn_006d16a0();	// HYPOTHESIS: a slot of the vftable

		Event m_event;
		unsigned long m_thread;
		DWORD m_threadId;
		bool m_stopped;
	};
}

#ifdef WONAPI_THREAD_DESTRUCTOR_BODIES	// MATCH-ONLY: for the unit whose original expands them
// FUNCTION: STARFLEETOP 0x006e0b50
inline WONAPI::Event::~Event() { ::CloseHandle( m_handle ); }
// FUNCTION: STARFLEETOP 0x006f2690
inline WONAPI::Thread::~Thread() {}
#endif

#endif	// WONAPI__Thread_h
