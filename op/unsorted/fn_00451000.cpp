// Unit:      unsorted/fn_00451000.cpp
// Functions: 0x00451045 to 0x00451045, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/c_00546027.h"

// HYPOTHESIS: the layout of the object; four tables of 25 signed counts. The names are not known.
struct fn_00451045_layout
{
	char field_00[0xc];
	signed char field_0c[25];
	signed char field_25[25];
	signed char field_3e[25];
	signed char field_57[25];
};

// Sums two pairs of tables and returns one minus their ratio, or 0 when the first sum is not
// positive. The two arguments are optional pointers that receive the sums.
// FUNCTION: STARFLEETOP 0x00451045
double c_00451045::fn_00451045( int param_1, int param_2 )
{
	fn_00451045_layout *data = (fn_00451045_layout *)this;
	int first = 0;
	int second = 0;
	double result = 0.0;
	int *total = param_1 ? (int *)param_1 : &first;
	int *part = param_2 ? (int *)param_2 : &second;
	*total = 0;
	*part = 0;
	int i;
	for( i = 0; i < 25; i++ )
	{
		if( data->field_0c[i] > -1 )
		{
			if( i != 8 && i != 9 )
			{
				*total += data->field_0c[i];
				*part += data->field_25[i];
			}
			else
			{
				*total += data->field_0c[i];
				*part += data->field_0c[i];
			}
		}
	}
	for( i = 0; i < 25; i++ )
	{
		if( data->field_3e[i] > -1 )
		{
			*total += data->field_3e[i];
			*part += data->field_57[i];
		}
	}
	int sum = *total;
	if( sum > 0 )
		result = 1.0 - (double)*part / sum;
	return result;
}
