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
#ifdef FN_0046DE63_OBJECT_COUNT	// MATCH-ONLY: for the unit whose 0x006d7740 expands the constructor
	fn_0046de63_Object() : fRefCount( 0 ) {}
#endif
#ifdef FN_0046DE63_OBJECT_INLINE_DESTRUCTOR	// MATCH-ONLY: 0x006d79d0 expands it
	virtual ~fn_0046de63_Object() {}
#else
	virtual ~fn_0046de63_Object();
#endif
#if defined( FN_0046DE63_EXPANDED_6 )	// MATCH-ONLY: a result and const, for a sixth such unit
	int fn_0046de63() const;
#elif defined( FN_0046DE63_EXPANDED_5 )	// MATCH-ONLY: another result, for a fifth such unit
	long fn_0046de63();
#elif defined( FN_0046DE63_EXPANDED_4 )	// MATCH-ONLY: a result, for a fourth such unit
	int fn_0046de63();
#elif defined( FN_0046DE63_EXPANDED_3 )	// MATCH-ONLY: const volatile, for a third such unit
	void fn_0046de63() const volatile;
#elif defined( FN_0046DE63_EXPANDED_2 )	// MATCH-ONLY: volatile, for a second unit that emits a copy: each needs a name of its own
	void fn_0046de63() volatile;
#elif defined( FN_0046DE63_EXPANDED )	// MATCH-ONLY: const gives the copy such a unit emits a name of its own
	void fn_0046de63() const;
#ifdef FN_0046DE63_CALLED	// MATCH-ONLY: set by unsorted/fn_006D2000.cpp alone, which also calls it
	void fn_0046de63();
#endif
#else
	void fn_0046de63();
#endif
#ifdef TELEMENT_006DBC40_COPY	// MATCH-ONLY: declared only for the unit of 0x006dcd00, which calls it
	fn_0046de63_Object* fn_006dcde0();	// HYPOTHESIS: takes a reference and returns the object
#endif

private:
	LONG fRefCount;
};

#if defined( FN_0046DE63_EXPANDED_6 )	// MATCH-ONLY: the same body for the sixth unit
inline int fn_0046de63_Object::fn_0046de63() const
{
	if( ::InterlockedDecrement( const_cast< LONG* >( &fRefCount ) ) <= 0 )
	{
		delete const_cast< fn_0046de63_Object* >( this );
	}
	return 0;
}
#elif defined( FN_0046DE63_EXPANDED_5 )	// MATCH-ONLY: the same body for the fifth unit
inline long fn_0046de63_Object::fn_0046de63()
{
	if( ::InterlockedDecrement( &fRefCount ) <= 0 )
	{
		delete this;
	}
	return 0;
}
#elif defined( FN_0046DE63_EXPANDED_4 )	// MATCH-ONLY: the same body for the fourth unit
inline int fn_0046de63_Object::fn_0046de63()
{
	if( ::InterlockedDecrement( &fRefCount ) <= 0 )
	{
		delete this;
	}
	return 0;
}
#elif defined( FN_0046DE63_EXPANDED_3 )	// MATCH-ONLY: the same body for the third unit
inline void fn_0046de63_Object::fn_0046de63() const volatile
{
	if( ::InterlockedDecrement( const_cast< LONG* >( &fRefCount ) ) <= 0 )
	{
		delete const_cast< fn_0046de63_Object* >( this );
	}
}
#elif defined( FN_0046DE63_EXPANDED_2 )	// MATCH-ONLY: the same body for the second unit
inline void fn_0046de63_Object::fn_0046de63() volatile
{
	if( ::InterlockedDecrement( const_cast< LONG* >( &fRefCount ) ) <= 0 )
	{
		delete const_cast< fn_0046de63_Object* >( this );
	}
}
#elif defined( FN_0046DE63_EXPANDED )	// MATCH-ONLY: the body of 0x0046de63, for a unit whose original expands it
inline void fn_0046de63_Object::fn_0046de63() const
{
	if( ::InterlockedDecrement( const_cast< LONG* >( &fRefCount ) ) <= 0 )
	{
		delete const_cast< fn_0046de63_Object* >( this );
	}
}
#endif

#endif
