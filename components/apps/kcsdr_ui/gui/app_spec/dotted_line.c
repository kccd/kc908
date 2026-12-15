


#include <stdlib.h>
#include <math.h>
#include "../common/common.h"
#include "app_spec.h"
#include "spec_menuBar.h"
#include "spec_display.h"
#include "dotted_line.h"


str_dotted_line hor_tri_line1;
str_dotted_line hor_peakthreshold_line1;
str_dotted_line ver_dot_line1;



void init_dotted_line_all(void)
{
	init_dotted_line(&hor_tri_line1, LV_COLOR_RED, 15, 5, 800, true, 0, spec_chart_height/2, "Trigger", 50, true);	//create horizontal dotted line :trigger
	init_dotted_line(&hor_peakthreshold_line1, LV_COLOR_ORANGE, 15, 5, 800, true, 0, spec_chart_height/2, "Threshold", 67, true);	//create horizontal dotted line :peak threshold

//	init_dotted_line(&ver_dot_line1, LV_COLOR_RED, 15, 5, 360, false, 400, 0, "Start", 38, true);//create vertical dotted line :
}

/*
 * initial and malloc dotted line
 * line total lenth:conditions: line_length % (dotline_length + dotline_space) = 0.
 * hor: ture: horizontal line,false:vertical line.
 * dotted_line begin coordinate: pos_x,pos_y.
 * const char *labtext: can only be "X1","X2","Y1","Y2",Two letter.
 * */
void init_dotted_line(str_dotted_line *dot_line, lv_color_t color, uint8_t dotline_length, uint8_t dotline_space, uint16_t line_length, bool hor,
		uint16_t pos_x, uint16_t pos_y, const char *lab_text, uint8_t lab_pix_width, bool solid)
{
	uint8_t i,j;
	if(dot_line->line != NULL)
		return;

	dot_line->dotline_length = dotline_length;	//15
	dot_line->dotline_space = dotline_space;	//5
	dot_line->lab_pix_width = lab_pix_width;
	if(hor == true)
		dot_line->line_length = line_length  - lab_pix_width;		//480 or 800, in fact length: dot_line->line_length minus DOT_LINE_LAB_XSIZE(lab_pix_width)
	else
		dot_line->line_length = line_length  - DOT_LINE_LAB_FONT_HIGHT;
	dot_line->pos_x = pos_x;					//0
	dot_line->pos_y = pos_y;					//20
	dot_line->hor = hor;						//true:horizontal line
	dot_line->solid = solid;					//true:dispalay solid line,(initial both solid line and dotted line)

//	dot_line->short_line_num = (dot_line->line_length) / (dot_line->dotline_length + dot_line->dotline_space) - 1;	// -1 :just reserved space for line_lab(lessen one short line).
	dot_line->short_line_num = (dot_line->line_length) / (dot_line->dotline_length + dot_line->dotline_space);

	//------------------initial about dotted line---------------------------
	//malloc line
//	if(dot_line->line == NULL)
	dot_line->line = (lv_obj_t **)malloc(sizeof(lv_obj_t *) * dot_line->short_line_num);
	//malloc points
	dot_line->line_points = (lv_point_t **)malloc(sizeof(lv_point_t *) * dot_line->short_line_num);
	for(i=0; i<dot_line->short_line_num; i++)
	{
		dot_line->line_points[i] = (lv_point_t *)malloc(sizeof(lv_point_t) * 2);
	}
	// points initial value
	for(i=0; i<dot_line->short_line_num; i++)
	{
		if(dot_line->hor == true)
		{
			for(j=0; j<2; j++)
			{
				dot_line->line_points[i][j].x = dot_line->pos_x + i*(dot_line->dotline_length + dot_line->dotline_space) + j*(dot_line->dotline_length - 1);
				dot_line->line_points[i][j].y = dot_line->pos_y;
//				debug("line_points[%d][%d].x=%d, line_points[%d][%d].y=%d\n", i,j,dot_line->line_points[i][j].x,i,j,dot_line->line_points[i][j].y);
			}
		}
		else
		{
			for(j=0; j<2; j++)
			{
				dot_line->line_points[i][j].x = dot_line->pos_x;
				dot_line->line_points[i][j].y = dot_line->pos_y + i*(dot_line->dotline_length + dot_line->dotline_space) + j*(dot_line->dotline_length - 1);
			}
		}
	}

	lv_style_copy(&dot_line->style_line, &lv_style_plain);
	dot_line->style_line.line.color = color;
	dot_line->style_line.line.width = 1;
	// create line
	for(i=0; i<dot_line->short_line_num; i++)
	{
		dot_line->line[i] = lv_line_create(spec_chart, NULL);
		lv_line_set_points(dot_line->line[i], dot_line->line_points[i], 2);
		lv_line_set_style(dot_line->line[i], &dot_line->style_line);
	}

	//------------------initial about solid line---------------------------
	// solid points initial value
	if(dot_line->hor == true)
	{
		dot_line->solid_points[0].x = dot_line->pos_x;
		dot_line->solid_points[0].y = dot_line->pos_y;
//		dot_line->solid_points[1].x = dot_line->pos_x + (dot_line->short_line_num-1)*(dot_line->dotline_length + dot_line->dotline_space) + (dot_line->dotline_length - 1);
		dot_line->solid_points[1].x = dot_line->pos_x + (dot_line->line_length - dot_line->dotline_space);
		dot_line->solid_points[1].y = dot_line->pos_y;
	}
	else
	{
		dot_line->solid_points[0].x = dot_line->pos_x;
		dot_line->solid_points[0].y = dot_line->pos_y;
		dot_line->solid_points[1].x = dot_line->pos_x;
//		dot_line->solid_points[1].y = dot_line->pos_y + (dot_line->short_line_num-1)*(dot_line->dotline_length + dot_line->dotline_space) + (dot_line->dotline_length - 1);
		dot_line->solid_points[1].y = dot_line->pos_y + (dot_line->line_length - dot_line->dotline_space);
	}

	// create solid line
	dot_line->solid_line = lv_line_create(spec_chart, NULL);
	lv_line_set_points(dot_line->solid_line, dot_line->solid_points, 2);
	lv_line_set_style(dot_line->solid_line, &dot_line->style_line);

	lv_style_copy(&dot_line->style_line_lab, &lv_style_plain);
	dot_line->style_line_lab.text.color = color;
	dot_line->style_line_lab.text.letter_space = 1;
	dot_line->style_line_lab.text.font = &arial_18;
	// create line label
	dot_line->line_lab = lv_label_create(spec_chart,NULL);
	lv_line_set_style(dot_line->line_lab,&dot_line->style_line_lab);
	if(dot_line->hor == true)
	{
		lv_obj_set_pos(dot_line->line_lab,dot_line->pos_x + dot_line->line_length - 0,dot_line->pos_y - (DOT_LINE_LAB_FONT_HIGHT>>1));
		lv_label_set_text(dot_line->line_lab,lab_text);
	}
	else
	{
		lv_obj_set_pos(dot_line->line_lab,dot_line->pos_x - (dot_line->lab_pix_width>>1),dot_line->pos_y + dot_line->line_length + dot_line->dotline_space - (DOT_LINE_LAB_FONT_HIGHT>>1));
		lv_label_set_text(dot_line->line_lab,lab_text);
	}

	if(dot_line->solid == true)
	{
		for(i=0; i<dot_line->short_line_num; i++)
		{
			lv_obj_set_hidden(dot_line->line[i], true);
		}
	}
	else
	{
		lv_obj_set_hidden(dot_line->solid_line, true);
	}

	hidden_dotted_line(dot_line,true);
}

void delete_dotted_line(str_dotted_line *dot_line)
{
	uint8_t i;
	if(dot_line->line == NULL)
		return;

	for(i=0; i<dot_line->short_line_num; i++)
	{
		lv_obj_del(dot_line->line[i]);
	}
	free((void *)dot_line->line);
	dot_line->line = NULL;

	for(i=0; i<dot_line->short_line_num; i++)
	{
		free((void *)dot_line->line_points[i]);
	}
	free((void *)dot_line->line_points );
	dot_line->line_points = NULL;

	lv_obj_del(dot_line->solid_line);
	dot_line->solid_line = NULL;

	lv_obj_del(dot_line->line_lab);
	dot_line->line_lab = NULL;
}

void delete_dotted_line_all(void)
{
	delete_dotted_line(&hor_tri_line1);
	delete_dotted_line(&hor_peakthreshold_line1);
	delete_dotted_line(&ver_dot_line1);
}

bool get_dotted_line_hidden(str_dotted_line *dot_line)
{
	bool rt = lv_obj_get_hidden(dot_line->line_lab);
	return rt;
}

/*
 * line_mode:true: solid line
 * */
void dotted_line_set_solid(str_dotted_line *dot_line, bool line_mode)
{
	bool is_hidden = get_dotted_line_hidden(dot_line);

	dot_line->solid = line_mode;

	if(is_hidden == false)
	{
		hidden_dotted_line(dot_line,true);
		draw_dotted_line(dot_line, dot_line->style_line.line.color, dot_line->pos_x, dot_line->pos_y);
		hidden_dotted_line(dot_line,false);
	}
}

/*
 * must be initialized before draw dotted line
 * horizontal: pos_x no used; vertical:pos_y no used
 * */
void draw_dotted_line(str_dotted_line *dot_line, lv_color_t color, uint16_t pos_x,  uint16_t pos_y)
{
	uint8_t i,j;
	if(dot_line->line == NULL)
		return;

	dot_line->pos_x = pos_x;
	dot_line->pos_y = pos_y;
	dot_line->style_line.line.color = color;

	if(dot_line->solid == true)
	{
		// points initial value
		if(dot_line->hor == true)
		{
			dot_line->solid_points[0].y = dot_line->pos_y;
			dot_line->solid_points[1].y = dot_line->pos_y;
			lv_obj_set_y(dot_line->line_lab, dot_line->pos_y - (DOT_LINE_LAB_FONT_HIGHT>>1));
		}
		else
		{
			dot_line->solid_points[0].x = dot_line->pos_x;
			dot_line->solid_points[1].x = dot_line->pos_x;
			lv_obj_set_x(dot_line->line_lab, dot_line->pos_x - (dot_line->lab_pix_width>>1));
		}
		lv_line_set_points(dot_line->solid_line, dot_line->solid_points, 2);
	}
	else
	{	//-----------draw dotted line---------------------------
		// points initial value
		for(i=0; i<dot_line->short_line_num; i++)
		{
			if(dot_line->hor == true)
			{
				for(j=0; j<2; j++)
				{
					dot_line->line_points[i][j].y = dot_line->pos_y;
					lv_obj_set_y(dot_line->line_lab, dot_line->pos_y - (DOT_LINE_LAB_FONT_HIGHT>>1));
				}
			}
			else
			{
				for(j=0; j<2; j++)
				{
					dot_line->line_points[i][j].x = dot_line->pos_x;
					lv_obj_set_x(dot_line->line_lab, dot_line->pos_x - (dot_line->lab_pix_width>>1));
				}
			}
		}
		for(i=0; i<dot_line->short_line_num; i++)
		{
			lv_line_set_points(dot_line->line[i], dot_line->line_points[i], 2);
		}
	}
}

/*
 * hidden the dotted line
 * */
void hidden_dotted_line(str_dotted_line *dot_line, bool hidden)
{
	uint8_t i;
	if(dot_line->line == NULL)
		return;

	if(hidden == true)
	{
		for(i=0; i<dot_line->short_line_num; i++)
		{
			lv_obj_set_hidden(dot_line->line[i], true);
		}
		lv_obj_set_hidden(dot_line->solid_line, true);
		lv_obj_set_hidden(dot_line->line_lab,true);
	}
	else
	{
		if(dot_line->solid == true)
		{
			lv_obj_set_hidden(dot_line->solid_line, false);
		}
		else
		{
			for(i=0; i<dot_line->short_line_num; i++)
			{
				lv_obj_set_hidden(dot_line->line[i], false);
			}
		}
		lv_obj_set_hidden(dot_line->line_lab,false);
	}
}














