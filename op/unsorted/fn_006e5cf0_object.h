//	fn_006e5cf0_object.h: a download, shared by fn_006E5000.cpp, 6000 and 7000.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006e5cf0_object_h
#define fn_006e5cf0_object_h 1

#include <string>
#include "unsorted/fn_006e0520_owner.h"
#include "unsorted/fn_006d0110_owner.h"

inline fn_006e0520_owner* fn_006e5be0_addref( fn_006e0520_owner* object )
{
	InterlockedIncrement( &object->mRefCount );
	return object;
}

inline void fn_006e5be0_release( fn_006e0520_owner* object )
{
	if( InterlockedDecrement( &object->mRefCount ) <= 0 )
		delete object;
}

// HYPOTHESIS: a smart pointer that holds a reference on a fn_006e0520_owner.
class fn_006e5be0_ref
{
public:
	void set( fn_006e0520_owner* object )
	{
		if( mPtr != object )
		{
			if( mPtr )
				fn_006e5be0_release( mPtr );
			mPtr = object ? fn_006e5be0_addref( object ) : 0;
		}
	}

	fn_006e0520_owner* mPtr;
};

// HYPOTHESIS: a download: the host and the path of its address, the status of the reply and a
// counted object with a value beside it; the class is not known, nor that these are all one class.
class fn_006e5cf0_object : public fn_006e0520_owner
{
public:
	void fn_006e5be0( fn_006e0520_owner* object, int value );
	bool fn_006e5c50( int error );
	bool fn_006e5c70( const char* line );
	bool fn_006e5cf0( const char* url );
	bool fn_006e5e90( const char* line );
	bool fn_006e6460();
	bool fn_006e65a0();
	void fn_006e77a0( fn_006e5cf0_object* other );

	char m_3c[0x44];
	fn_006d0110_owner* m_80;
	std::string m_84;	// HYPOTHESIS: a host, used with port 80 when m_b8 is empty
	std::string m_94;	// HYPOTHESIS: the path the request names
	std::string m_a4;	// HYPOTHESIS: the stored file's name; handed on to the download that follows a redirect
	char m_b4[4];
	std::string m_b8;	// HYPOTHESIS: a host, with its port behind it
	unsigned short m_c8;
	std::string m_cc;
	std::string m_dc;
	long m_ec;
	long m_f0;	// the stored file's time, and its size (0x006e65a0)
	long m_f4;
	std::string m_f8;
	int m_108;
	fn_006e5be0_ref m_10c;
	int m110;
	bool m_114;
	fn_006e5be0_ref m118;
	int m11c;
	int m_120;
};

#endif
