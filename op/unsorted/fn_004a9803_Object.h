//	fn_004a9803_Object.h: what the slot 83 of a ship's system object returns.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004a9803_Object_h
#define fn_004a9803_Object_h 1

class fn_owner_type;
class tIndividualShipSystem;

class fn_004a9803_Object
{
public:
	// The counts are kept in 32nds: these take and return whole units.
	unsigned short fn_0043800f( short param_1 );
	bool fn_00438070( short param_1, int param_2 );
	// HYPOTHESIS: bool; 0x004380e2 tests only the low byte of its argument.
	unsigned short fn_004380e2( bool param_1 );
	// 0x00437a2f reads the count as a signed word and the choice as a byte.
	void fn_00437a2f( short param_1, bool param_2 );
	// HYPOTHESIS: (count, team, the attacker kept at +0xa0); its caller is not written yet.
	bool fn_00437a72( short param_1, int param_2, int param_3 );
	float fn_00438105();

	// HYPOTHESIS: the roles of the members.
	char	pad00[0x2c];
	fn_owner_type	*field_2c;
	char	pad30[0x94 - 0x30];
	float	field_94;
	short	field_98;	// HYPOTHESIS: the count, in whole units
	char	pad9a[0x2];
	float	field_9c;
	char	pada0[0xb0 - 0xa0];
	// HYPOTHESIS: the four bridges and the highest strength seen, as tBridgeGroupSystem has them.
	tIndividualShipSystem	*field_b0;
	tIndividualShipSystem	*field_b4;
	tIndividualShipSystem	*field_b8;
	tIndividualShipSystem	*field_bc;
	float	field_c0;
};

#endif	// fn_004a9803_Object_h
