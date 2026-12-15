


#ifndef DOTTED_LINE_H_
#define DOTTED_LINE_H_





#define 	DOT_LINE_LAB_FONT_HIGHT			16



typedef struct	{
	lv_point_t **line_points;
	lv_obj_t ** line;
	lv_obj_t *	solid_line;
	lv_point_t solid_points[2];
	lv_obj_t * line_lab;
	lv_style_t style_line_lab;
	lv_style_t style_line;
	uint8_t dotline_length;
	uint8_t dotline_space;
	uint16_t line_length;
	uint8_t short_line_num;
	uint16_t pos_y;
	uint16_t pos_x;
	uint8_t lab_pix_width;

	bool hor;
	bool solid;
}str_dotted_line;

extern str_dotted_line 	hor_tri_line1;
extern str_dotted_line hor_peakthreshold_line1;
extern str_dotted_line 	ver_dot_line1;

void init_dotted_line_all(void);
void init_dotted_line(str_dotted_line *dot_line, lv_color_t color, uint8_t dotline_length, uint8_t dotline_space, uint16_t line_length, bool hor,
		uint16_t pos_x, uint16_t pos_y, const char *lab_text, uint8_t lab_pix_width, bool solid);
void delete_dotted_line(str_dotted_line *dot_line);
void delete_dotted_line_all(void);
void draw_dotted_line(str_dotted_line *dot_line, lv_color_t color, uint16_t pos_x,  uint16_t pos_y);
void hidden_dotted_line(str_dotted_line *dot_line, bool hidden);
void dotted_line_set_solid(str_dotted_line *dot_line, bool line_mode);





#endif

