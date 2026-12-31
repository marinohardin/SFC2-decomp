//	tWONMemberCallback.h: the lobby service's callback on a member function.
// Evidence:  class (RTTI: tWONMemberCallback<...>, WONAPI::RefCount; original file unknown)

#ifndef tWONMemberCallback_h
#define tWONMemberCallback_h 1

namespace WONAPI { class RefCount
	{
	public:
#ifdef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: for the unit of 0x006e03d0, whose constructor zeroes the count
		// HYPOTHESIS: the count at +4.
		RefCount() : m_count( 0 ) {}
		virtual ~RefCount() {}

		long m_count;
#else
		RefCount() {}
		virtual ~RefCount() {}
#endif
	};
}

// HYPOTHESIS: the callback adds nothing its destructor must end; its base is RefCount.
template< class tnObject, class tnArgument >
class tWONMemberCallback : public WONAPI::RefCount
{
public:
	tWONMemberCallback() {}
	tWONMemberCallback( tnObject* object, void (tnObject::*method)( tnArgument ) ) :
		m_count( 0 ),
		m_object( object ),
		m_method( method )
	{
	}
	~tWONMemberCallback();
	void fn_005d6f55( tnArgument argument );
	void fn_005d8e72( tnArgument argument );

	// HYPOTHESIS: the reference count of RefCount, the object, and the member called on it.
	long m_count;
	tnObject* m_object;
	void (tnObject::*m_method)( tnArgument );
};

#endif	// tWONMemberCallback_h
