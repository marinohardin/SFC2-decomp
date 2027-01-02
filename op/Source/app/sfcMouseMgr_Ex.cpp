// Unit:      Source/app/sfcMouseMgr_Ex.cpp
// Functions: 0x0040b6e7 to 0x0040bb41, 2 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "dmp3d/common/stream_basicfile.h"
#include "unsorted/fn_0040b659_Object.h"
#include "unsorted/fn_0040b688_cursor.h"
#include "unsorted/fn_0040bb5e_Rec.h"
#include "unsorted/fn_0040bb8f_Rec.h"
#include "unsorted/fn_0040bc01_Rec.h"
#include "unsorted/fn_0040bc96_Rec.h"

// Reads a Windows cursor file (one 256-colour image of at most 32 by 32) and appends its image to
// the cursor's list. line is the file's name. The empty lines keep the line numbers of the throws.
// FUNCTION: STARFLEETOP 0x0040b6e7
void fn_0040b688_cursor::fn_0040b6e7(tBasicFile *stream, char *line)
{
#line 268
	if (stream->mOpenForRead(line))
	{
		tStream_BasicFile input(stream, true);
		fn_0040b659_Object *image = 0;

		try
		{
			fn_0040bb5e_Rec header;
			header.fn_0040bb5e(&input);

			if (header.m_02 != 2)
				throw tErrInfo(__FILE__, __LINE__, "Cursor file is invalid.\n");


			if (header.m_04 != 1)
				throw tErrInfo(__FILE__, __LINE__, "Cursor file is invalid.\n");


			fn_0040bb8f_Rec entry;
			entry.fn_0040bb8f(&input);





			if (entry.m_00 > 32 || entry.m_01 > 32)
				throw tErrInfo(__FILE__, __LINE__, "Cursor image is too big.\n");



			input.mSetPos(entry.m_0c);

			fn_0040bc01_Rec info;
			info.fn_0040bc01(&input);




			if (info.m_04 > 32
				|| info.m_08 / 2 > 32
				|| info.m_0e != 8
				|| info.m_10 != 0)
				throw tErrInfo(__FILE__, __LINE__, "Cursor image is too big.\n");


			unsigned int colors = info.m_20;
			if (colors == 0)
				colors = 256;



			fn_0040b659_Object *created = new fn_0040b659_Object;	// MATCH-ONLY: set through a second pointer, the registers of 0x0040b6e7 need it
			image = created;
			if (image == 0)
				throw tErrInfo(__FILE__, __LINE__, "Out of memory.\n");



			image->m_4 = entry.m_04;
			image->m_6 = entry.m_06;
			image->m_8 = entry.m_00;
			image->m_a = entry.m_01;

			image->m_c = ((image->m_8 * 8 + 31) & ~31) / 8;
			image->m_10 = new char[image->m_a * image->m_c];

			image->m_1c = new char[colors * 4];

			image->m_14 = ((image->m_8 + 31) & ~31) / 8;
			image->m_18 = new char[image->m_a * image->m_14];


			if (image->m_1c == 0 || image->m_18 == 0 || image->m_10 == 0)
				throw tErrInfo(__FILE__, __LINE__, "Out of memory.\n");

			for (unsigned int i = 0; i < colors; i++)
			{
				fn_0040bc96_Rec color;
				color.fn_0040bc96(&input);
				int offset = i * 4;
				image->m_1c[offset] = color.m_00;
				image->m_1c[offset + 1] = color.m_01;
				image->m_1c[offset + 2] = color.m_02;
				image->m_1c[offset + 3] = (char)0xff;
			}
			// The file holds the bottom row first.
			int height = image->m_a;
			char *row;
			int y;


			row = image->m_10 + (height - 1) * image->m_c;

			for (y = 0; y < height; y++)
			{


				if (!input.mGet(row, image->m_c))
					throw tErrInfo(__FILE__, __LINE__, "Error reading cursor image.\n");
				row -= image->m_c;
			}



			row = image->m_18 + (height - 1) * image->m_14;
			for (y = 0; y < height; y++)
			{
				if (!input.mGet(row, image->m_14))
					throw tErrInfo(__FILE__, __LINE__, "Error reading cursor image.\n");
				row -= image->m_14;
			}

			fn_0040b659_Object *last = 0;
			fn_0040b659_Object *next = (fn_0040b659_Object *)m_c;
			while (next)
			{
				last = next;
				next = next->m_0;
			}
			if (last)
				last->m_0 = image;
			else
				m_c = (struct fn_0040c183_image *)image;
			image->m_0 = 0;
			m_8++;
		}
		catch (tErrInfo error)
		{
			if (image)
			{
				image->fn_0040b659();
				delete image;
			}
		}
		stream->mClose();
	}
}
#line 158 "sfcMouseMgr_Ex.cpp"
