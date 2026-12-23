//	tEdge.h: tEdge, one side of the triangle the software 3D view is filling.
//	Names and signatures are the SDK library's symbols (?mNewRight@tEdge@@QAEXXZ at 0x006ad7d0 to
//	?mSetVtxsRGB@tEdge@@SAJXZ at 0x006adeb0).

#ifndef tEdge_h
#define tEdge_h 1

// Size 0x3c: the left edge is at 0x00c7c3d0 and the next global at 0x00c7c40c, the right edge at
// 0x00c7c510 and the next global at 0x00c7c54c. All values are fixed point with 19 fraction bits.
// Each value and its step per line come from the vertex words named beside them (see
// g_00c7c438): mNewLeft sets those of a textured triangle, mNewLeftRGB those of a coloured one,
// mNewRight the first word's only.
class tEdge
{
public:
	void mNewRight();    // 0x006ad7d0
	void mNewLeft();    // 0x006ad890
	void mNewLeftRGB();    // 0x006ada90
	// One line down; past the edge's last line, the next edge. 0 when the triangle is done.
	unsigned char mStepLeft();    // 0x006adc90
	unsigned char mStepRight();    // 0x006add10
	unsigned char mStepLeftRGB();    // 0x006add60
	// Find the top and bottom vertices and set up both edges; the top's second word, or -1 when
	// the triangle covers no line.
	static long mSetVtxs();    // 0x006adde0
	static long mSetVtxsRGB();    // 0x006adeb0

	long field_0000;    // the lines left
	long field_0004;    // step of field_0020
	long field_0008;    // step of field_0038
	long field_000c;    // step of field_0024
	long field_0010;    // step of field_0028
	long field_0014;    // step of field_002c
	long field_0018;    // step of field_0030
	long field_001c;    // step of field_0034
	long field_0020;    // vertex word 0
	long field_0024;    // vertex word 3
	long field_0028;    // vertex word 4
	long field_002c;    // vertex word 8
	long field_0030;    // vertex word 7
	long field_0034;    // vertex word 6
	long field_0038;    // vertex word 2
};

typedef char tEdge_size_is_0x3c[ sizeof( tEdge ) == 0x3c ? 1 : -1 ];

extern tEdge g_00c7c3d0;    // the left edge
extern tEdge g_00c7c510;    // the right edge

// The triangle's three vertices, nine words each, written by 0x006adf80: x, y, 1/w, the two
// texture coordinates, a word nothing writes, then blue, green and red (red is the shade of a
// textured triangle). HYPOTHESIS: a structure in the original; its name is not known.
extern long g_00c7c438[3][9];
// Pointers into it: the edges' current vertices, the lowest vertex, the first and the last.
extern long *g_00c7c564;    // left
extern long *g_00c7c4b0;    // right
extern long *g_00c7c424;    // lowest
extern long *g_00c7c554;    // first
extern long *g_00c7c55c;    // last

#endif // tEdge_h
