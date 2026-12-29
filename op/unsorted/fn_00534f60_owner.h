//	fn_00534f60_owner.h: the class of the object at 0x00c2f468.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00534f60_owner_h
#define fn_00534f60_owner_h 1

// HYPOTHESIS: the class and name of the global at 0x00c2f468 are not known.
class fn_00534f60_owner
{
public:
	void fn_00534f60();
	// HYPOTHESIS: argument types unknown; 0x0045bed7 passes 0 and then 1 or 0.
	void fn_005352b7( bool a, bool b );
};

// MATCH-ONLY: the unit that defines the object names it as the tSetupScript its constructor makes it.
#ifndef FN_00534F60_OWNER_NO_GLOBAL
extern fn_00534f60_owner g_00c2f468;
#endif

#endif	// fn_00534f60_owner_h
