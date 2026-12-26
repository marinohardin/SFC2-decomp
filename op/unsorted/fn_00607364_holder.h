//	fn_00607364_holder.h: shared by unsorted/fn_00607364.cpp and unsorted/fn_005F722E.cpp.

#if !defined( fn_00607364_holder_h )
#define fn_00607364_holder_h 1

// HYPOTHESIS: a holder with an ownership flag at +0x00 that deletes the object it points to through its
// virtual destructor; the names are unknown.
class fn_00607364_target
{
public:
	virtual ~fn_00607364_target();
};

class fn_00607364_holder
{
public:
	void fn_00607364();

	bool	m_00;
	fn_00607364_target	*m_04;
};

#endif
