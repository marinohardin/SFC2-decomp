//	tHelpMgr_Base.h: tHelpMgr_Base, the abstract quick-tip help manager.
// Evidence:  class (RTTI; original file unknown)

#ifndef tHelpMgr_Base_h
#define tHelpMgr_Base_h 1

// The vtable (0x007a37bc) holds the deleting destructor and thirteen _purecall slots
// (0x00737f86), so every method after the destructor is pure. Their names are not known; each
// takes the name of tHelpMgr_SFC's override in the same slot (vtable 0x007a3780). Signatures
// from those overrides. Size 4 (RTTI class recovery; the vtable pointer only).
// HYPOTHESIS: the signatures, each confirmed by its override only.
class tHelpMgr_Base
{
public:
#ifdef THELPMGR_BASE_INLINE_DESTRUCTOR
	inline
#endif
	virtual ~tHelpMgr_Base();
	virtual unsigned char fn_004c4fbb( void ) = 0;				// slot 1
	virtual void fn_004c500b( void ) = 0;						// slot 2
	virtual void fn_004c4de4( void ) = 0;						// slot 3
	virtual void fn_004c502a( void ) = 0;						// slot 4
	virtual void fn_004c5035( void ) = 0;						// slot 5
	virtual unsigned char fn_004c5040( void ) = 0;				// slot 6
	virtual void fn_004c5049( void ) = 0;						// slot 7
	virtual void fn_004c5080( void ) = 0;						// slot 8
	virtual void fn_004c5091( unsigned char ) = 0;				// slot 9
	virtual unsigned char fn_00508f68( void ) = 0;				// slot 10
	virtual unsigned char fn_004c50cf( int * ) = 0;				// slot 11
	virtual void fn_004c50b0( int, int, int ) = 0;				// slot 12
	virtual void fn_004c51fb( const char * ) = 0;				// slot 13
};

typedef char tHelpMgr_Base_size_is_0x4[sizeof(tHelpMgr_Base) == 0x4 ? 1 : -1];

// The original's destructor is inline (0x004c4d57 and tHelpMgr_SFC's 0x004c4d90 expand it); its
// claimed copy (0x004c4d50) is in tHelpMgr_Base.cpp.
// MATCH-ONLY: a unit that expands it defines THELPMGR_BASE_INLINE_DESTRUCTOR.
#if defined( THELPMGR_BASE_INLINE_DESTRUCTOR ) && !defined( tHelpMgr_Base_cpp )
inline tHelpMgr_Base::~tHelpMgr_Base()
{
}
#endif

#endif	// tHelpMgr_Base_h
