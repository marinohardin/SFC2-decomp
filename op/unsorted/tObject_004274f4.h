//	tObject_004274f4.h: the object a fleet entry's buttons are forwarded to, shared with the unit of its functions.

#if !defined( tObject_004274f4_h )
#define tObject_004274f4_h

// HYPOTHESIS: the object fn_004274f4 of the object at 0x0090be60 returns for a fleet ID; the
// fleet entry's buttons are forwarded to it.
class tObject_004274f4
{
public:
	bool fn_005250f1(int param_1, int param_2);
	bool fn_005251af(int param_1, int param_2);
	bool fn_00525205(int param_1, int param_2);
	// HYPOTHESIS: the number of the fleet's entries, as 0x004c2f74 places the entry by it.
	unsigned short fn_00524fa9();
	int fn_0052518f(int param_1);
	int fn_005251e5(int param_1);
	unsigned char fn_00525228(int param_1);
	int fn_00525270(int param_1);
	bool fn_005252a2(int param_1);
	bool fn_00525236(int param_1);
	bool fn_0052524a(int param_1, int param_2);
	void fn_00525290(int param_1, int param_2);
	// HYPOTHESIS: makes the ship with this ID the leader (+0x24), and moves it to the front of
	// the list when the flag is set; false when the ship is not in the list.
	bool fn_00525001(int param_1, bool param_2);
	// HYPOTHESIS: on this class because it reads the leader at +0x24; its callers are not known.
	void fn_005254c2(int param_1);
	// HYPOTHESIS: on this class because both call members of it on their own object; 0x005257b2 is
	// the formation's update and ends with 0x0052559e.
	void fn_0052559e();
	void fn_005257b2();

	// HYPOTHESIS: 0x005253d7 sets these two and 0x0048ba83 hands them to 0x0048bb67.
	char field_0x0[0x28];
	int field_0x28;
	int field_0x2c;
};

#endif // tObject_004274f4_h
