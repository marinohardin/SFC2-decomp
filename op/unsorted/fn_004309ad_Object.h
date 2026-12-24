//	fn_004309ad_Object.h: the ten bytes 0x004309ad initializes.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004309ad_Object_h
#define fn_004309ad_Object_h 1

// The definition is in unsorted/fn_00430981.cpp.
void* __fastcall fn_004309ad( void* object );

// HYPOTHESIS: the ten bytes 0x004309ad initializes, by the widths of its stores; 0x00432cea's
// record holds one at +0xe0. The first member is the index of the session's script.
struct fn_004309ad_Object
{
	// MATCH-ONLY: 0x004309ad is most likely this constructor; it is claimed as a free function, so
	// tState_IPandIPX's constructor (0x00474f0b) reaches it through this inline one.
	fn_004309ad_Object() { fn_004309ad( this ); }

	short m_0;
	char m_2;
	char m_3;
	char m_4;
	short m_6;
	char m_8;
	char m_9;
};

#endif	// fn_004309ad_Object_h
