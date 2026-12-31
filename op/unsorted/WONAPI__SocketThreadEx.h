//	WONAPI__SocketThreadEx.h: the library's socket threads, SocketThread and SocketThreadEx.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__SocketThreadEx_h
#define WONAPI__SocketThreadEx_h 1

#include <windows.h>
#include <string.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__Thread.h"

namespace WONAPI { class AsyncSocket; }	// in unsorted/fn_006D1000.cpp

// HYPOTHESIS: a member that makes and deletes its critical section.
class fn_006d1ad0_section
{
public:
	fn_006d1ad0_section() { ::InitializeCriticalSection( &m_section ); }
	~fn_006d1ad0_section() { ::DeleteCriticalSection( &m_section ); }

	CRITICAL_SECTION m_section;
};

// Names from the exe's RTTI; 0x006d1ad0 stores both vftables. HYPOTHESIS: the members.
namespace WONAPI { class SocketThread : public WONAPI::Thread
	{
	public:
		SocketThread() {}
#ifndef WONAPI_SOCKETTHREAD_IMPLICIT_DESTRUCTOR	// MATCH-ONLY: unsorted/fn_006D1000.cpp expands the compiler's own
		virtual ~SocketThread();	// 0x006d1f80 deletes through it
#endif

		fn_006d1ad0_section field_18;
	};
}

// HYPOTHESIS: a 0x14-byte value with the constructor 0x006d1e90 and the destructor 0x006d1eb0.
class fn_006d1e90_object
{
public:
	fn_006d1e90_object();
	~fn_006d1e90_object();

	char m_00[ 0x14 ];
};

// HYPOTHESIS: an array that grows; its constructor is 0x006d1e50, its destructor 0x006d2a20.
template< class T > class fn_006d1e50_array
{
public:
	fn_006d1e50_array();
	~fn_006d1e50_array();

	void reserve( int capacity )
	{
		if( capacity > m_capacity )
		{
			T* old = m_data;
			T* data = new T[ capacity ];
			m_data = data;
			if( m_count )
				memcpy( data, old, m_count * sizeof( T ) );
			delete[] old;
			m_capacity = capacity;
		}
	}
	void add( T value )
	{
		if( m_count == m_capacity )
			reserve( m_capacity * 2 < 0x20 ? 0x20 : m_capacity * 2 );
		m_data[ m_count ] = value;
		m_count++;
	}

	T* m_data;
	unsigned int m_count;
	int m_capacity;
};

// The two instantiations share one body each (0x006d1e50, 0x006d2a20).
template<> fn_006d1e50_array< unsigned int >::fn_006d1e50_array();
template<> fn_006d1e50_array< unsigned int >::~fn_006d1e50_array();

// HYPOTHESIS: as the array above, with the destructor 0x006d1e60, which deletes the pointer at +4.
class fn_006d1e60_array
{
public:
	fn_006d1e60_array();
	~fn_006d1e60_array();

	unsigned int m_count;	// HYPOTHESIS: the members at +0 and +8
	void* m_data;
	int m_capacity;
};

namespace WONAPI { class SocketThreadEx : public WONAPI::SocketThread
	{
	public:
		SocketThreadEx();
		virtual ~SocketThreadEx();	// 0x006d1fa0

		fn_006d1e90_object field_30[ 3 ];
		fn_006d1e50_array< unsigned int > field_6c[ 3 ];
		fn_006d1e50_array< void* > field_90[ 3 ];
		WONAPI::SmartPtr< WONAPI::AsyncSocket > field_b4;
		fn_006d1e60_array field_b8[ 3 ];
	};
}

#endif	// WONAPI__SocketThreadEx_h
