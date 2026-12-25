//	fn_004b2f8b_SubState.h: the current sub-state of the tactical state.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004b2f8b_SubState_h
#define fn_004b2f8b_SubState_h 1

class c_0046aa10_message;

// HYPOTHESIS: the current sub-state of the tactical state; only its sixth and eighth slots, which
// say whether it took the message or the input event, are used here. The name is this project's own.
class fn_004b2f8b_SubState
{
public:
	virtual void vfunction1() = 0;
	virtual void vfunction2() = 0;
	virtual void vfunction3() = 0;
	virtual void vfunction4() = 0;
	virtual void vfunction5() = 0;
	virtual bool vfunction6( c_0046aa10_message *msg ) = 0;
	virtual void vfunction7() = 0;
	virtual bool vfunction8( long *event ) = 0;
};

#endif	// fn_004b2f8b_SubState_h
