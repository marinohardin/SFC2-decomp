//	fn_0046de63_Object.h
//
#if !defined( fn_0046de63_Object_h )
#define fn_0046de63_Object_h

#include <windows.h>

// HYPOTHESIS: the owner of 0x0046de63 is a reference-counted object with a virtual
// destructor at slot 0 and its count at +4; its real class is not known yet.
class fn_0046de63_Object
{
public:
	virtual ~fn_0046de63_Object();
#ifdef FN_0046DE63_EXPANDED	// MATCH-ONLY: const gives the copy such a unit emits a name of its own
	void fn_0046de63() const;
#else
	void fn_0046de63();
#endif

private:
	LONG fRefCount;
};

#ifdef FN_0046DE63_EXPANDED	// MATCH-ONLY: the body of 0x0046de63, for a unit whose original expands it
inline void fn_0046de63_Object::fn_0046de63() const
{
	if( ::InterlockedDecrement( const_cast< LONG* >( &fRefCount ) ) <= 0 )
	{
		delete const_cast< fn_0046de63_Object* >( this );
	}
}
#endif

#endif
