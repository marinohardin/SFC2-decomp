//	tWONMemberCallback.h: the lobby service's callback on a member function.
// Evidence:  class (RTTI: tWONMemberCallback<...>, WONAPI::RefCount; original file unknown)

#ifndef tWONMemberCallback_h
#define tWONMemberCallback_h 1

namespace WONAPI { class RefCount
	{
	public:
#ifdef WONAPI_REFCOUNT_COUNT	// MATCH-ONLY: for the unit whose 0x006d41f0 shows that the base sets the count
		RefCount() : m_count( 0 ) {}

		long m_count;
#else
		RefCount() {}
#endif
		virtual ~RefCount();
	};
}

#ifndef WONAPI_REFCOUNT_DTOR_DECLARED	// MATCH-ONLY: for the unit whose original calls it (0x006d42c0)
// FUNCTION: STARFLEETOP 0x006d2860
inline WONAPI::RefCount::~RefCount() {}
#endif

// HYPOTHESIS: the callback adds nothing its destructor must end; its base is RefCount.
template< class tnObject, class tnArgument >
class tWONMemberCallback : public WONAPI::RefCount
{
public:
	tWONMemberCallback() {}
	tWONMemberCallback( tnObject* object, void (tnObject::*method)( tnArgument ) ) :
#ifndef WONAPI_REFCOUNT_COUNT
		m_count( 0 ),
#endif
		m_object( object ),
		m_method( method )
	{
	}
	~tWONMemberCallback();
	void fn_005d6f55( tnArgument argument );
	void fn_005d8e72( tnArgument argument );

	// HYPOTHESIS: the reference count of RefCount, the object, and the member called on it.
#ifndef WONAPI_REFCOUNT_COUNT
	long m_count;
#endif
	tnObject* m_object;
	void (tnObject::*m_method)( tnArgument );
};

#endif	// tWONMemberCallback_h
