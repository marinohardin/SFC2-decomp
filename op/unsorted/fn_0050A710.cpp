// Unit:      unsorted/fn_0050A710.cpp
// Functions: 0x0050a710 to 0x0050ad96, 10 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#define STREAM_BASE_WRITER
#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLSurface.h"
#include <string.h>

char* fn_0050ae13();
class fn_0040163a_Object;
int __fastcall fn_0040163a(fn_0040163a_Object *object);	// a surface's width
int __fastcall fn_0040164c(fn_0040163a_Object *object);	// and its height

extern "C" __declspec(dllimport) void* __stdcall CreateThread(void* attributes, unsigned long stackSize, unsigned long (__stdcall *start)(void*), void* param, unsigned long flags, unsigned long* threadId);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void* thread, int priority);

unsigned long __stdcall fn_0050a745(void* param);

// HYPOTHESIS: the parameter is the thread's start argument; the symbol table's prototype is not trusted.
// FUNCTION: STARFLEETOP 0x0050a710
int fn_0050a710(void* param)
{
	unsigned long threadId;
	void* thread = CreateThread(0, 0, fn_0050a745, param, 0, &threadId);
	if (thread != 0) {
		SetThreadPriority(thread, -1);
	}
	return thread != 0;
}

// HYPOTHESIS: a Windows bitmap file's header, 14 packed bytes; 0x0050abac writes it to the stream.
#pragma pack( push, 2 )
struct fn_0050abac_Object
{
	unsigned char	m00[2];		// 'B', 'M'
	unsigned long	m02;
	unsigned short	m06;
	unsigned short	m08;
	unsigned long	m0a;		// where the pixels start

	void fn_0050abac(tStream_Base *stream);
};
#pragma pack( pop )

// HYPOTHESIS: a BITMAPINFOHEADER and its 256 colours or three masks; 0x0050ac31 writes it.
struct fn_0050ac31_Object
{
	unsigned long	m00;
	long			m04;		// width
	long			m08;		// height
	unsigned short	m0c;
	unsigned short	m0e;		// bits a pixel
	unsigned long	m10;		// compression: 0 none, 3 masks
	unsigned long	m14;		// size of the pixels
	long			m18;
	long			m1c;
	unsigned long	m20;
	unsigned long	m24;
	union
	{
		unsigned char	m28[256][4];
		unsigned long	masks[3];
	};

	void fn_0050ac31(tStream_Base *stream);
	void fn_0050acb6(tStream_Base *stream);	// the header alone
};

// Writes the surface to the next screenshot file as a bitmap, then deletes the surface.
// HYPOTHESIS: not exact by the order of two instructions at the end of the loop over the rows: the
// original steps the row's pointer (sub esi) before the counter (inc), here the counter comes first.
// With the pointer's step in both branches, and the counter's in the for, the instructions are all
// in order but the stack slots move. One step of each after a plain if keeps the counter in esi.
// A try block around the two mPut calls gives the original's order, registers and slots, but adds
// the stores of its state: something in the original's loop may have that effect and leave no code.
// The symbol table lists the second handler (from 0x0050ab5c) as a function of its own, so the
// score leaves it out.
// FUNCTION: STARFLEETOP 0x0050a745
unsigned long __stdcall fn_0050a745(void* param)
{
	tGLSurface* surface = (tGLSurface*)param;
	if (surface != 0) {
		char* name = fn_0050ae13();
		if (name != 0 && *name != 0 && surface->mLock()) {
			int width = fn_0040163a((fn_0040163a_Object*)surface);
			int height = fn_0040164c((fn_0040163a_Object*)surface);
			long pitch = surface->mGetPitch();
			unsigned char* bits = (unsigned char*)surface->mGetBitsPtr();
			if (width > 0 && height > 0 && pitch != 0 && bits != 0) {
				tBasicFile* file = tBasicFile::mNewBasicFile();
				try {
					if (file == 0)
						throw "ScreenShot(): Could not create file object\n";
					if (file->mOpenForRead(name))
						throw "ScreenShot(): File already exists\n";
					if (!file->mOpenForWrite(name))
						throw "ScreenShot(): Could not create file\n";

					const tGLPixFmt& format = surface->mGetPixFmt();
					unsigned long red = format.field_0004[0].field_0000;
					unsigned long green = format.field_0004[1].field_0000;
					unsigned long blue = format.field_0004[2].field_0000;
					unsigned long bpp = format.field_0038;
					unsigned long rowSize = ((bpp * width + 31) / 8) & ~3;
					unsigned long pixelSize = (bpp + 7) / 8;

					fn_0050abac_Object fileHeader;
					memset(&fileHeader, 0, sizeof(fileHeader));
					fileHeader.m00[0] = 'B';
					fileHeader.m00[1] = 'M';
					fileHeader.m06 = 0;
					fileHeader.m02 = 0;
					fileHeader.m08 = 0;
					fileHeader.m0a = 0;

					fn_0050ac31_Object info;
					memset(&info, 0, sizeof(info));
					info.m00 = 0x28;
					info.m04 = width;
					info.m08 = height;
					info.m0c = 1;
					info.m0e = (unsigned short)bpp;
					info.m10 = 0;
					info.m14 = rowSize * height;
					info.m18 = 0;
					info.m1c = 0;
					info.m20 = 0;
					info.m24 = 0;

					switch (bpp) {
					case 8:
						{
							fileHeader.m0a = 0x436;
							info.m10 = 0;
							const tGLRgbQuad* palette = surface->mGetPalette();
							if (palette == 0)
								throw "ScreenShot(): Could not get palette for 8bit surface\n";
							for (int i = 0; i < 256; i++) {
								info.m28[i][0] = palette[i].field_0x00;
								info.m28[i][1] = palette[i].field_0x01;
								info.m28[i][2] = palette[i].field_0x02;
								info.m28[i][3] = 0;
							}
						}
						break;
					case 16:
						if (blue == 0x1f && green == 0x3e0 && red == 0x7c00) {
							info.m10 = 0;
							fileHeader.m0a = 0x36;
						} else {
							info.m10 = 3;
							info.masks[0] = red;
							info.masks[1] = green;
							info.masks[2] = blue;
							fileHeader.m0a = 0x42;
						}
						break;
					case 24:
						fileHeader.m0a = 0x436;
						if (blue != 0xff || green != 0xff00 || red != 0xff0000)
							throw "ScreenShot(): Pixel format for this 24BPP surface not supported\n";
						info.m10 = 0;
						fileHeader.m0a = 0x36;
						break;
					case 32:
						if (blue == 0xff && green == 0xff00 && red == 0xff0000) {
							info.m10 = 0;
							fileHeader.m0a = 0x36;
						} else {
							info.m10 = 3;
							info.masks[0] = red;
							info.masks[1] = green;
							info.masks[2] = blue;
							fileHeader.m0a = 0x42;
						}
						break;
					default:
						throw "ScreenShot(): Surface bitdepth not supported\n";
					}

					tStream_BasicFile stream(file, true);
					fileHeader.fn_0050abac(&stream);
					info.fn_0050ac31(&stream);

					bits += (height - 1) * pitch;
					unsigned long lineSize = pixelSize * width;
					unsigned long padSize = rowSize - lineSize;
					unsigned char pad[4] = { 0, 0, 0, 0 };
					int y = 0;
					while (y < height) {
						stream.mPut(bits, lineSize);
						// MATCH-ONLY: the counter's step is in both branches; the compiler joins them,
						// and only then keeps the row's pointer, not the counter, in a register.
						if (padSize != 0) {
							stream.mPut(pad, padSize);
							y++;
						} else {
							y++;
						}
						bits -= pitch;
					}

					surface->mUnlock();
					delete surface;
					surface = 0;
					file->mClose();
					file->mDispose();
					return 1;
				}
				catch (char* message) {
					surface->mUnlock();
					if (file != 0) {
						file->mClose();
						file->mDispose();
					}
					delete surface;
					return 0;
				}
				catch (tErrInfo error) {
					surface->mUnlock();
					if (file != 0) {
						file->mClose();
						file->mDispose();
					}
					delete surface;
					return 0;
				}
			}
		}
		delete surface;
	}
	return 0;
}

// HYPOTHESIS: four bytes (a colour, perhaps); the class is not known.
struct fn_0050ad96_Object
{
	unsigned char	m00[4];

	void fn_0050ad96(tStream_Base *stream);
};

// HYPOTHESIS: inline writers that take the value by copy and are chained, as the shared stack slots show; operator<< is a guess.
inline tStream_Base& operator<<(tStream_Base& stream, unsigned char value)
{
	stream.mByteOutput(&value, sizeof(value));
	return stream;
}

inline tStream_Base& operator<<(tStream_Base& stream, unsigned short value)
{
	stream.mByteOutput(&value, sizeof(value));
	return stream;
}

inline tStream_Base& operator<<(tStream_Base& stream, unsigned long value)
{
	stream.mByteOutput(&value, sizeof(value));
	return stream;
}

inline tStream_Base& operator<<(tStream_Base& stream, long value)
{
	stream.mByteOutput(&value, sizeof(value));
	return stream;
}

// FUNCTION: STARFLEETOP 0x0050abac
void fn_0050abac_Object::fn_0050abac(tStream_Base *stream)
{
	*stream << m00[0] << m00[1];
	*stream << m02;
	*stream << m06 << m08;
	*stream << m0a;
}

// FUNCTION: STARFLEETOP 0x0050ac31
void fn_0050ac31_Object::fn_0050ac31(tStream_Base *stream)
{
	fn_0050acb6(stream);
	if (m10 == 3) {
		unsigned long a = masks[0];
		stream->mByteOutput(&a, 4);
		unsigned long b = masks[1];
		stream->mByteOutput(&b, 4);
		unsigned long c = masks[2];
		stream->mByteOutput(&c, 4);
	} else if (m0e <= 8) {
		int count = m20;
		if (count == 0)
			count = 256;
		for (int i = 0; i < count; i++)
			((fn_0050ad96_Object*)m28[i])->fn_0050ad96(stream);
	}
}

// FUNCTION: STARFLEETOP 0x0050acb6
void fn_0050ac31_Object::fn_0050acb6(tStream_Base *stream)
{
	*stream << m00 << m04 << m08;
	*stream << m0c << m0e << m10;
	*stream << m14 << m18 << m1c;
	*stream << m20 << m24;
}

// FUNCTION: STARFLEETOP 0x0050ad96
void fn_0050ad96_Object::fn_0050ad96(tStream_Base *stream)
{
	unsigned char a = m00[0];
	stream->mByteOutput(&a, 1);
	unsigned char b = m00[1];
	stream->mByteOutput(&b, 1);
	unsigned char c = m00[2];
	stream->mByteOutput(&c, 1);
	unsigned char d = m00[3];
	stream->mByteOutput(&d, 1);
}
