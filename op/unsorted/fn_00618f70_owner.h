//	fn_00618f70_owner.h: the provider object of the serial connection.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00618f70_owner_h
#define fn_00618f70_owner_h 1

#include <vector>

#include "unsorted/fn_00618850_owner.h"
#include "unsorted/fn_00618990_Element.h"
#include "unsorted/fn_00619a00_owner.h"

// HYPOTHESIS: a serial port and its settings; the size and the values fit DirectPlay's.
struct fn_006191a0_PortAddress
{
	unsigned long f0;	// the port's number
	unsigned long f4;	// the baud rate
	unsigned long f8;	// the stop bits
	unsigned long fC;	// the parity
	unsigned long f10;	// the flow control
};

// HYPOTHESIS: the kind of 0x00618850's class with the number 4; its list holds the serial ports
// 0x00619080 finds.
class fn_00618f70_owner : public fn_00618850_owner
{
public:
	fn_00618f70_owner( const fn_00618850_elem* a1, int a2, const void* a3 );
	void fn_00619080();
	void fn_006191a0( const fn_00619a00_owner* pPort, int baudRate, int parity, int stopBits, int flowControl );

	unsigned char m_24;	// HYPOTHESIS: the number of elements in use
	fn_00618990_Element m_28[3];
	std::vector< fn_00619a00_owner > m_70;
	fn_006191a0_PortAddress m_80;
};

#endif	// fn_00618f70_owner_h
