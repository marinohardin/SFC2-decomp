//	WONAPI__SocketThreadEx.h: the library's socket threads, SocketThread and SocketThreadEx.
// Evidence:  rtti (original file unknown)

#ifndef WONAPI__SocketThreadEx_h
#define WONAPI__SocketThreadEx_h 1

#include <windows.h>
#include <string.h>
#include "unsorted/WONAPI__SocketOp.h"
#include "unsorted/WONAPI__Thread.h"

namespace WONAPI { class AsyncSocket; }	// in unsorted/fn_006D1000.cpp
class fn_006d2360_object;	// in unsorted/fn_006D2000.cpp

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
		// HYPOTHESIS: the next three slots; only the call of the last, with 1000, is known.
		virtual void fn_vfunction3();
		virtual void fn_vfunction4();
		virtual void fn_vfunction5( DWORD timeout );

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

// HYPOTHESIS: a set of sockets for select() that grows; its destructor is 0x006d1e60. The memory is
// the count and the sockets, as a fd_set has them (0x006d24f0).
class fn_006d1e60_array
{
public:
	fn_006d1e60_array();
	~fn_006d1e60_array();

	void assign( const fn_006d1e50_array< unsigned int >& sockets )
	{
		int capacity = sockets.m_capacity;
		if( m_capacity < capacity )
		{
			delete[] m_data;
			m_data = new unsigned int[ capacity + 1 ];
			m_set = reinterpret_cast< fd_set* >( m_data );
			m_capacity = capacity;
		}
		memcpy( m_set->fd_array, sockets.m_data, sockets.m_count * sizeof( unsigned int ) );
		m_set->fd_count = sockets.m_count;
	}

	int m_capacity;
	unsigned int* m_data;
	fd_set* m_set;
};

namespace WONAPI { class SocketThreadEx : public WONAPI::SocketThread
	{
	public:
		SocketThreadEx();
		virtual ~SocketThreadEx();	// 0x006d1fa0
		void fn_006d2110( fn_006d2360_object* object );	// a slot of the vftable
		void fn_006d2350( fn_006d2360_object* object );
		void fn_006d24d0();
		void fn_006d24f0( unsigned long timeout );	// a slot of the vftable
		void fn_006d27e0();	// a slot of the vftable

		fn_006d1e90_object field_30[ 3 ];
		fn_006d1e50_array< unsigned int > field_6c[ 3 ];
		fn_006d1e50_array< void* > field_90[ 3 ];
		WONAPI::SmartPtr< WONAPI::AsyncSocket > field_b4;
		fn_006d1e60_array field_b8[ 3 ];
	};
}

#endif	// WONAPI__SocketThreadEx_h
