//	c_0043127f_node.h: a node of the player list tNetControl keeps at field_8CB8.
// Evidence:  class (original name and file unknown)

#ifndef c_0043127f_node_h
#define c_0043127f_node_h 1

// HYPOTHESIS: the 0xa8-byte list node built by 0x0043127f and kept at field_8CB8. 0x00433685
// sends field_9C, field_A0 and field_A4 as three 4-byte fields of tNetMsg_kPlayerInfo.
class c_0043127f_node
{
public:
	c_0043127f_node();	// 0x004314c2
	c_0043127f_node *next;
	char field_4[ 0x68 - 0x4 ];
	int field_68;
	unsigned char field_6C;
	unsigned char field_6D;
	unsigned char field_6E;
	int field_70;
	int field_74;
	int field_78;
	int field_7C;
	int field_80;
	int field_84;
	double field_88;
	int field_90;
	unsigned char field_94;
	char field_95[ 7 ];
	int field_9C;
	int field_A0;
	int field_A4;
};

#endif	// c_0043127f_node_h
