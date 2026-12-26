//	fn_00613f80_Target.h: the session description 0x00616540 fills and 0x00610f50 edits.

#ifndef fn_00613f80_Target_h
#define fn_00613f80_Target_h

// HYPOTHESIS: 0x00616540 hands the session description it read to this member function.
// HYPOTHESIS: 0x00613f20 is its constructor and 0x006140e0 its destructor. The fields follow
// DirectPlay's DPSESSIONDESC2 (flags at +0x04, the most players at +0x28), with 4 bytes more.
class fn_00613f80_Target
{
public:
	fn_00613f80_Target();	// 0x00613f20
	~fn_00613f80_Target();	// 0x006140e0
	void fn_00613f80( void* pDesc );

	unsigned long	m00;
	unsigned long	m04;
	char			m08[0x28 - 0x08];
	unsigned long	m28;
	char			m2c[0x54 - 0x2c];
};

#endif // fn_00613f80_Target_h
