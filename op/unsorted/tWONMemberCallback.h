//	tWONMemberCallback.h: the lobby service's callback on a member function.
// Evidence:  class (RTTI: tWONMemberCallback<...>, WONAPI::RefCount; original file unknown)

#ifndef tWONMemberCallback_h
#define tWONMemberCallback_h 1

namespace WONAPI { class RefCount
	{
	public:
#ifdef WONAPI_REFCOUNT_COUNT
		// MATCH-ONLY: 0x006cdb50 clears the count before it stores this class's vftable, so the count is a
		// member here. The classes of the units without the switch still declare it themselves.
		RefCount() : field_04( 0 ) {}
		virtual ~RefCount();

		long field_04;	// HYPOTHESIS: the reference count
#else
		RefCount() {}
		virtual ~RefCount();
#endif
	};
}

// FUNCTION: STARFLEETOP 0x006d2860
inline WONAPI::RefCount::~RefCount() {}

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
