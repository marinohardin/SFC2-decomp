//	fn_006AF000.h: the software renderer's textured spans, which tSWView3D::mDrawTriangle
//	(0x006adf80) calls once per line of a triangle.
#ifndef fn_006AF000_h
#define fn_006AF000_h 1

// The arguments: the pixel count, the 16-bit pixels, the 16-bit depths (the ZTest functions only),
// then 13.19 fixed point values: the depth (ZTest only), u, v and the shade.
// mDrawTriangle picks one by four tests: the shade's step is 0 (Flat, whose last argument is the
// shade already shifted to a table row) or not (Gouraud), the texture has a transparent colour
// (ColorKey: the body skips texels equal to the byte at 0x00c7c560), the depth test is on (ZTest)
// and depths are written (ZWrite, tSWView3D::field_5fc5).
void Gouraud_Tex_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006af060
void Gouraud_Tex( int count, unsigned short *pixels, long u, long v, long shade );    // 0x006af240
void Flat_Tex_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006af3d0
void Flat_Tex_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006af580
void Flat_Tex( int count, unsigned short *pixels, long u, long v, long shade );    // 0x006af720
void Gouraud_Tex_ColorKey_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006af870
void Gouraud_Tex_ColorKey_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006afa80
void Gouraud_Tex_ColorKey( int count, unsigned short *pixels, long u, long v, long shade );    // 0x006afc80
void Flat_Tex_ColorKey_ZTest_ZWrite( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006afe20
void Flat_Tex_ColorKey_ZTest( int count, unsigned short *pixels, unsigned short *depths, long z, long u, long v, long shade );    // 0x006afff0

#endif // fn_006AF000_h
