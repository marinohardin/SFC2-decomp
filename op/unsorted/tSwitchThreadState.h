//	tSwitchThreadState.h
#if !defined( tSwitchThreadState_h )
#define tSwitchThreadState_h

// HYPOTHESIS: only the constructor and destructors are declared.
class tSwitchThreadState
{
public:
	tSwitchThreadState();
	virtual ~tSwitchThreadState();
	void* scalar_deleting_destructor(unsigned char flags);

private:
	// HYPOTHESIS: not recovered; 0x007134c0 allocates 0xc bytes.
	char field_04[0xc - 4];
};

#endif
