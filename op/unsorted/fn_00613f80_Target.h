//	fn_00613f80_Target.h: the session description 0x00616540 fills and 0x00610f50 edits.

#ifndef fn_00613f80_Target_h
#define fn_00613f80_Target_h

// HYPOTHESIS: a GUID of the description, declared here so that the header needs no windows.h.
struct fn_00613f80_Id
{
	unsigned long	m_0;
	unsigned short	m_4;
	unsigned short	m_6;
	unsigned char	m_8[8];
};

// HYPOTHESIS: 0x00616540 hands the session description it read to this member function, which
// copies it with its two strings and returns the object.
// HYPOTHESIS: 0x00613f20 is its constructor and 0x006140e0 its destructor. The fields follow
// DirectPlay's DPSESSIONDESC2 (flags at +0x04, the most players at +0x28), with 4 bytes more.
class fn_00613f80_Target
{
public:
	fn_00613f80_Target();	// 0x00613f20
	fn_00613f80_Target( void* pDesc );	// 0x00613f50
	~fn_00613f80_Target();	// 0x006140e0
	fn_00613f80_Target& fn_00613f80( void* pDesc );

	unsigned long	m00;
	unsigned long	m04;
	fn_00613f80_Id	m08;
	fn_00613f80_Id	m18;
	unsigned long	m28;
	unsigned long	m2c;
	char*			m30;	// the session's name
	char*			m34;	// the password
	unsigned long	m38;
	unsigned long	m3c;
	unsigned long	m40;
	unsigned long	m44;
	unsigned long	m48;
	unsigned long	m4c;
	bool			m50;	// true when the object owns the two strings
};

#endif // fn_00613f80_Target_h
