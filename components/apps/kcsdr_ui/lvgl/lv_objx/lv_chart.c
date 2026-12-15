/**
 * @file lv_chart.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "../../lv_conf.h"
#if USE_LV_CHART != 0
//kcsdr add
#include "../lv_core/lv_vdb.h"
#include "lv_chart.h"
#include "../lv_draw/lv_draw.h"
#include "../lv_themes/lv_theme.h"
#include "stdlib.h"
static int DPX_data[800 *341];
static int dpx_att;
static uint16_t dpx_frame_count;
static void free_dpx_data(void)
{
//	if(DPX_data != NULL)
//	{
//		free(DPX_data);
//		DPX_data = NULL;
//	}
	dpx_frame_count = 0;
}
//kcsdr add
uint8_t lv_chart_series_opa = 0;	//kcsdr add
uint8_t vdb_bk_copy_buff[LV_VDB_SIZE_IN_BYTES];	//kcsdr add
lv_vdb_t vdb_bk_copy_p = {.buf = (lv_color_t *) vdb_bk_copy_buff};

/*********************
 *      DEFINES
 *********************/
#define LV_CHART_YMIN_DEF   0
#define LV_CHART_YMAX_DEF   100
#define LV_CHART_HDIV_DEF   3
#define LV_CHART_VDIV_DEF   5
#define LV_CHART_PNUM_DEF   10

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static bool lv_chart_design(lv_obj_t * chart, const lv_area_t * mask, lv_design_mode_t mode);
static lv_res_t lv_chart_signal(lv_obj_t * chart, lv_signal_t sign, void * param);
static void lv_chart_draw_div(lv_obj_t * chart, const lv_area_t * mask);
static void lv_chart_draw_lines(lv_obj_t * chart, const lv_area_t * mask);
static void lv_chart_draw_points(lv_obj_t * chart, const lv_area_t * mask);
static void lv_chart_draw_points_one(lv_obj_t * chart, const lv_area_t * mask);
static void lv_chart_draw_cols(lv_obj_t * chart, const lv_area_t * mask);
static void lv_chart_draw_vertical_lines(lv_obj_t * chart, const lv_area_t * mask);
static void lv_chart_draw_areas(lv_obj_t * chart, const lv_area_t * mask);
//static void lv_chart_draw_areas_ys(lv_obj_t * chart, const lv_area_t * mask);

static void lv_chart_draw_dpx(lv_obj_t * chart, const lv_area_t * mask);

/**********************
 *  STATIC VARIABLES
 **********************/
static lv_design_func_t ancestor_design_f;
static lv_signal_func_t ancestor_signal;


/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/
static void lv_chart_limt_ys(lv_point_t *p1,lv_point_t *p2,lv_coord_t h,lv_coord_t y_ofs)
{
	if(p1->y <= y_ofs  + 1 )
	{
		p1->y = y_ofs  + 1;
	}
	else if(p1->y >= y_ofs + h - 2)
	{
		p1->y = y_ofs + h - 2;
	}
	if(p2->y <= y_ofs + 1)
	{
		p2->y = y_ofs + 1;
	}
	else if(p2->y > y_ofs + h - 2)
	{
		p2->y = y_ofs + h - 2;
	}
}

static void lv_chart_limt_ys_area(lv_area_t *p,lv_coord_t h,lv_coord_t y_ofs)
{
	if(p->y1 <= y_ofs  + 1 )
	{
		p->y1 = y_ofs  + 1;
	}
	else if(p->y1 >= y_ofs + h - 2)
	{
		p->y1 = y_ofs + h - 2;
	}
	if(p->y2 <= y_ofs + 1)
	{
		p->y2 = y_ofs + 1;
	}
	else if(p->y2 > y_ofs + h - 2)
	{
		p->y2 = y_ofs + h - 2;
	}
}
/**
 * Create a chart background objects
 * @param par pointer to an object, it will be the parent of the new chart background
 * @param copy pointer to a chart background object, if not NULL then the new object will be copied from it
 * @return pointer to the created chart background
 */
lv_obj_t * lv_chart_create(lv_obj_t * par, lv_obj_t * copy)
{
    /*Create the ancestor basic object*/
    lv_obj_t * new_chart = lv_obj_create(par, copy);
    lv_mem_assert(new_chart);
    if(new_chart == NULL) return NULL;

    /*Allocate the object type specific extended data*/
    lv_chart_ext_t * ext = lv_obj_allocate_ext_attr(new_chart, sizeof(lv_chart_ext_t));
    lv_mem_assert(ext);
    if(ext == NULL) return NULL;

    lv_ll_init(&ext->series_ll, sizeof(lv_chart_series_t));
    ext->series.num = 0;
    ext->ymin = LV_CHART_YMIN_DEF;
    ext->ymax = LV_CHART_YMAX_DEF;
    ext->hdiv_cnt = LV_CHART_HDIV_DEF;
    ext->vdiv_cnt = LV_CHART_VDIV_DEF;
    ext->point_cnt = LV_CHART_PNUM_DEF;
    ext->type = LV_CHART_TYPE_LINE;
    ext->series.opa = LV_OPA_COVER;
    ext->series.dark = LV_OPA_50;
    ext->series.width = 2;
    ext->user_type = 0;
    ext->is_need_label = false;

    if(ancestor_design_f == NULL) ancestor_design_f = lv_obj_get_design_func(new_chart);
    if(ancestor_signal == NULL) ancestor_signal = lv_obj_get_signal_func(new_chart);

    lv_obj_set_signal_func(new_chart, lv_chart_signal);
    lv_obj_set_design_func(new_chart, lv_chart_design);

    /*Init the new chart background object*/
    if(copy == NULL) {
        lv_obj_set_size(new_chart, LV_HOR_RES / 3, LV_VER_RES / 3);

        /*Set the default styles*/
        lv_theme_t * th = lv_theme_get_current();
        if(th) {
            lv_chart_set_style(new_chart, th->chart);
        } else {
            lv_chart_set_style(new_chart, &lv_style_pretty);
        }

    } else {
        lv_chart_ext_t * ext_copy = lv_obj_get_ext_attr(copy);
        ext->type = ext_copy->type;
        ext->ymin = ext_copy->ymin;
        ext->ymax = ext_copy->ymax;
        ext->hdiv_cnt = ext_copy->hdiv_cnt;
        ext->vdiv_cnt = ext_copy->vdiv_cnt;
        ext->point_cnt = ext_copy->point_cnt;
        ext->series.opa =  ext_copy->series.opa;
        ext->user_type = ext_copy->user_type;

        /*Refresh the style with new signal function*/
        lv_obj_refresh_style(new_chart);
    }

    return new_chart;
}

/*======================
 * Add/remove functions
 *=====================*/

/**
 * Allocate and add a data series to the chart
 * @param chart pointer to a chart object
 * @param color color of the data series
 * @return pointer to the allocated data series
 */
lv_chart_series_t * lv_chart_add_series(lv_obj_t * chart, lv_color_t color)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    lv_chart_series_t * ser = lv_ll_ins_head(&ext->series_ll);
    lv_mem_assert(ser);
    if(ser == NULL) return NULL;

    lv_coord_t def = (ext->ymin + ext->ymax) >> 1;	/*half range as default value*/
    ser->color = color;
    ser->points = lv_mem_alloc(sizeof(float) * ext->point_cnt);
    //KC_SDR ADD
    ser->opa = ext->series.opa;


    uint16_t i;
    float * p_tmp = ser->points;
    for(i = 0; i < ext->point_cnt; i++) {
        *p_tmp = def;
        p_tmp++;
    }

    ext->series.num++;

    return ser;
}
//KC_SDR ADD
lv_chart_series_t * lv_chart_add_series_opa(lv_obj_t * chart, lv_color_t color, lv_opa_t opa, uint8_t head_or_tail)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    lv_chart_series_t * ser;
    if(head_or_tail == 0)
    	ser = lv_ll_ins_head(&ext->series_ll);
    else
    	ser = lv_ll_ins_tail(&ext->series_ll);
    lv_mem_assert(ser);
    if(ser == NULL) return NULL;

    lv_coord_t def = (ext->ymin + ext->ymax) >> 1;	/*half range as default value*/
    ser->color = color;
    ser->points = lv_mem_alloc(sizeof(float) * ext->point_cnt);
    ser->opa = opa;
    uint16_t i;
    float * p_tmp = ser->points;
    for(i = 0; i < ext->point_cnt; i++) {
        *p_tmp = def;
        p_tmp++;
    }

    ext->series.num++;

    return ser;
}

/**
 * Clear the point of a serie
 * @param chart pointer to a chart object
 * @param serie pointer to the chart's serie to clear
 */
void lv_chart_clear_serie(lv_obj_t * chart, lv_chart_series_t * serie)
{
    if(chart == NULL || serie == NULL)
        return;
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    if(ext == NULL)
        return;
    for(uint32_t i = 0; i < ext->point_cnt; i++)
    {
        serie->points[i] = LV_CHART_POINT_DEF;
    }
}

/**
 * @brief free and delete a data series from the chart,
 * @param ser pointer to a series of the chart object
 */
lv_chart_series_t * lv_chart_del_series(lv_obj_t * chart, lv_chart_series_t *ser)
{
    if(ser == NULL)	return NULL;
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    lv_ll_rem(&ext->series_ll, ser);
    lv_mem_free(ser->points);
    lv_mem_free(ser);
    ser->points = NULL;
    ser = NULL;
    ext->series.num--;
    return NULL;
}

/*=====================
 * Setter functions
 *====================*/

/**
 * Set the number of horizontal and vertical division lines
 * @param chart pointer to a graph background object
 * @param hdiv number of horizontal division lines
 * @param vdiv number of vertical division lines
 */
void lv_chart_set_div_line_count(lv_obj_t * chart, uint8_t hdiv, uint8_t vdiv)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    if(ext->hdiv_cnt == hdiv && ext->vdiv_cnt == vdiv) return;

	ext->hdiv_cnt = hdiv;
	ext->vdiv_cnt = vdiv;

    lv_obj_invalidate(chart);
}

/**
 * Set the minimal and maximal y values
 * @param chart pointer to a graph background object
 * @param ymin y minimum value
 * @param ymax y maximum value
 */
void lv_chart_set_range(lv_obj_t * chart, lv_coord_t ymin, lv_coord_t ymax)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	if(ext->ymin == ymin && ext->ymax == ymax) return;

	ext->ymin = ymin;
	ext->ymax = ymax;

	lv_chart_refresh(chart);
}

/**
 * Set a new type for a chart
 * @param chart pointer to a chart object
 * @param type new type of the chart (from 'lv_chart_type_t' enum)
 */
void lv_chart_set_type(lv_obj_t * chart, lv_chart_type_t type)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	if(ext->type == type) return;

	ext->type = type;

	lv_chart_refresh(chart);
}

/**
 * Set the number of points on a data line on a chart
 * @param chart pointer r to chart object
 * @param point_cnt new number of points on the data lines
 */
void lv_chart_set_point_count(lv_obj_t * chart, uint16_t point_cnt)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	if(ext->point_cnt == point_cnt) return;

	lv_chart_series_t *ser;
	uint16_t point_cnt_old = ext->point_cnt;
	uint16_t i;
    lv_coord_t def = (ext->ymin + ext->ymax) >> 1;  /*half range as default value*/

	if(point_cnt < 1) point_cnt = 1;

	LL_READ_BACK(ext->series_ll, ser) {
		ser->points = lv_mem_realloc(ser->points, sizeof(lv_coord_t) * point_cnt);

	        lv_mem_assert(ser->points);
                if(ser->points == NULL) return;
		/*Initialize the new points*/
		if(point_cnt > point_cnt_old) {
		    for(i = point_cnt_old - 1; i < point_cnt; i++) {
		        ser->points[i] = def;
		    }
		}
	}

	ext->point_cnt = point_cnt;
	lv_chart_refresh(chart);
}

/**
 * Set the opacity of the data series
 * @param chart pointer to a chart object
 * @param opa opacity of the data series
 */
void lv_chart_set_series_opa(lv_obj_t * chart, lv_opa_t opa)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    if(ext->series.opa == opa) return;

    ext->series.opa = opa;
    lv_obj_invalidate(chart);
}

/**
 * Set the line width or point radius of the data series
 * @param chart pointer to a chart object
 * @param width the new width
 */
void lv_chart_set_series_width(lv_obj_t * chart, lv_coord_t width)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    if(ext->series.width == width) return;

    ext->series.width = width;
    lv_obj_invalidate(chart);
}
/**
 * Set the dark effect on the bottom of the points or columns
 * @param chart pointer to a chart object
 * @param dark_eff dark effect level (LV_OPA_TRANSP to turn off)
 */
void lv_chart_set_series_darking(lv_obj_t * chart, lv_opa_t dark_eff)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    if(ext->series.dark == dark_eff) return;

    ext->series.dark = dark_eff;
    lv_obj_invalidate(chart);
}

/**
 * Initialize all data points with a value
 * @param chart pointer to chart object
 * @param ser pointer to a data series on 'chart'
 * @param y the new value  for all points
 */
//void lv_chart_init_points(lv_obj_t * chart, lv_chart_series_t * ser, lv_coord_t y)
void lv_chart_init_points(lv_obj_t * chart, lv_chart_series_t * ser, float y)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    uint16_t i;
    for(i = 0; i < ext->point_cnt; i++) {
        ser->points[i] = y;
    }
    lv_chart_refresh(chart);
}

/**
 * Set the value s of points from an array
 * @param chart pointer to chart object
 * @param ser pointer to a data series on 'chart'
 * @param y_array array of 'lv_coord_t' points (with 'points count' elements )
 */
//void lv_chart_set_points(lv_obj_t * chart, lv_chart_series_t * ser, lv_coord_t * y_array)
void lv_chart_set_points(lv_obj_t * chart, lv_chart_series_t * ser, float * y_array)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    memcpy(ser->points, y_array, ext->point_cnt * (sizeof(float)));
    lv_chart_refresh(chart);
}

void lv_chart_set_points_not_refresh(lv_obj_t * chart, lv_chart_series_t * ser, float * y_array)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    memcpy(ser->points, y_array, ext->point_cnt * (sizeof(float)));
//    lv_chart_refresh(chart);
}

/**
 * Shift all data right and set the most right data on a data line
 * @param chart pointer to chart object
 * @param ser pointer to a data series on 'chart'
 * @param y the new value of the most right data
 */
void lv_chart_set_next(lv_obj_t * chart, lv_chart_series_t * ser, lv_coord_t y)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);

	uint16_t i;
	for(i = 0; i < ext->point_cnt - 1; i++) {
		ser->points[i] = ser->points[i + 1];
	}

	ser->points[ext->point_cnt - 1] = y;
	lv_chart_refresh(chart);

}

/*=====================
 * Getter functions
 *====================*/

/**
 * Get the type of a chart
 * @param chart pointer to chart object
 * @return type of the chart (from 'lv_chart_t' enum)
 */
lv_chart_type_t lv_chart_get_type(lv_obj_t * chart)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    return ext->type;
}

/**
 * Get the data point number per data line on chart
 * @param chart pointer to chart object
 * @return point number on each data line
 */
uint16_t lv_chart_get_point_cnt(lv_obj_t * chart)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    return ext->point_cnt;
}

/**
 * Get the opacity of the data series
 * @param chart pointer to chart object
 * @return the opacity of the data series
 */
lv_opa_t lv_chart_get_series_opa(lv_obj_t * chart)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    return ext->series.opa;
}

/**
 * Get the data series width
 * @param chart pointer to chart object
 * @return the width the data series (lines or points)
 */
lv_coord_t lv_chart_get_series_width(lv_obj_t * chart)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    return ext->series.width;
}

/**
 * Get the dark effect level on the bottom of the points or columns
 * @param chart pointer to chart object
 * @return dark effect level (LV_OPA_TRANSP to turn off)
 */
lv_opa_t lv_chart_get_series_darking(lv_obj_t * chart)
{
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    return ext->series.dark;
}

/*=====================
 * Other functions
 *====================*/

/**
 * Refresh a chart if its data line has changed
 * @param chart pointer to chart object
 */
void lv_chart_refresh(lv_obj_t * chart)
{
    lv_obj_invalidate(chart);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

/**
 * Handle the drawing related tasks of the chart backgrounds
 * @param chart pointer to an object
 * @param mask the object will be drawn only in this area
 * @param mode LV_DESIGN_COVER_CHK: only check if the object fully covers the 'mask_p' area
 *                                  (return 'true' if yes)
 *             LV_DESIGN_DRAW: draw the object (always return 'true')
 *             LV_DESIGN_DRAW_POST: drawing after every children are drawn
 * @param return true/false, depends on 'mode'
 */
static bool lv_chart_design(lv_obj_t * chart, const lv_area_t * mask, lv_design_mode_t mode)
{
    if(mode == LV_DESIGN_COVER_CHK) {
    	/*Return false if the object is not covers the mask_p area*/
    	return ancestor_design_f(chart, mask, mode);
    } else if(mode == LV_DESIGN_DRAW_MAIN) {
		/*Draw the background*/
        lv_draw_rect(&chart->coords, mask, lv_obj_get_style(chart), lv_obj_get_opa_scale(chart));
		lv_chart_draw_div(chart, mask);
		lv_chart_draw_lines(chart, mask);

//		lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
//		if(ext->type & LV_CHART_TYPE_LINE) lv_chart_draw_lines(chart, mask);
//		if(ext->type & LV_CHART_TYPE_COLUMN) lv_chart_draw_cols(chart, mask);
//		if(ext->type & LV_CHART_TYPE_POINT) lv_chart_draw_points(chart, mask);
//      if(ext->type & LV_CHART_TYPE_VERTICAL_LINE) lv_chart_draw_vertical_lines(chart, mask);
    }
    return true;
}

/**
 * Signal function of the chart background
 * @param chart pointer to a chart background object
 * @param sign a signal type from lv_signal_t enum
 * @param param pointer to a signal specific variable
 */
static lv_res_t lv_chart_signal(lv_obj_t * chart, lv_signal_t sign, void * param)
{
    lv_res_t res;

    /* Include the ancient signal function */
    res = ancestor_signal(chart, sign, param);
    if(res != LV_RES_OK) return res;

    if(sign == LV_SIGNAL_CLEANUP) {
        lv_coord_t ** datal;
        lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
        LL_READ(ext->series_ll, datal) {
            lv_mem_free(*datal);
        }
        lv_ll_clear(&ext->series_ll);
    } else if(sign == LV_SIGNAL_GET_TYPE) {
        lv_obj_type_t * buf = param;
        uint8_t i;
        for(i = 0; i < LV_MAX_ANCESTOR_NUM - 1; i++) {  /*Find the last set data*/
            if(buf->type[i] == NULL) break;
        }
        buf->type[i] = "lv_chart";
    }

    return res;
}
//ys add //最大横向表格的数量 50个
static lv_coord_t div_label_length[50];
//ys add
//refresh db/div label obj need set this
void lv_chart_get_div_obj(lv_obj_t *chart,lv_obj_t **p)
{

	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	int i = 0;
//	printf("ext->hdiv_cnt = %d\n",ext->hdiv_cnt);
	for(i = 0;i < ext->hdiv_cnt; i++)
	{
		div_label_length[i] = lv_obj_get_width(p[i]);
//		printf("div_label_length[%d] = %d\n",i,div_label_length[i]);
	}
}
//ys add
//creat chart is set
void lv_chart_set_isNeed_label(lv_obj_t *chart,bool isNeed)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	ext->is_need_label = isNeed;
}

/**
 * Draw the division lines on chart background
 * @param chart pointer to chart object
 * @param mask mask, inherited from the design function
 */
static void lv_chart_draw_div(lv_obj_t * chart, const lv_area_t * mask)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	lv_style_t * style = lv_obj_get_style(chart);
	lv_opa_t opa_scale = lv_obj_get_opa_scale(chart);

	uint8_t div_i;
	uint8_t div_i_end;
	uint8_t div_i_start;
	lv_point_t p1;
	lv_point_t p2;
	lv_coord_t w = lv_obj_get_width(chart);
	lv_coord_t h = lv_obj_get_height(chart);
	lv_coord_t x_ofs = chart->coords.x1;
	lv_coord_t y_ofs = chart->coords.y1;


	if(ext->hdiv_cnt != 0) {
        /*Draw slide lines if no border*/
        if(style->body.border.width != 0) {
            div_i_start = 1;
            div_i_end = ext->hdiv_cnt;
        } else {
            div_i_start = 0;
            div_i_end = ext->hdiv_cnt + 1;
        }

        p1.x = 0 + x_ofs;
        p2.x = w + x_ofs;
        for(div_i = div_i_start; div_i <= div_i_end; div_i++) {
            p1.y = (int32_t)((int32_t)h * div_i) / (ext->hdiv_cnt + 1);
            p1.y +=  y_ofs;
            if(div_i == div_i_start) p1.y += (style->line.width >> 1) + 1;  /*The first line might not be visible*/
            if(div_i == div_i_end) p1.y -= (style->line.width >> 1) + 1;  /*The last line might not be visible*/
            //ys add
            if(ext->is_need_label == true)
            {
//            	printf("div_i = %d\n",div_i);
            	p1.x = x_ofs + div_label_length[div_i - 1] + 5;
            }
            p2.y = p1.y;
            lv_draw_line(&p1, &p2, mask, style, opa_scale);
        }
	}

	if(ext->vdiv_cnt != 0) {
        /*Draw slide lines if no border*/
        if(style->body.border.width != 0) {
            div_i_start = 1;
            div_i_end = ext->vdiv_cnt;
        } else {
            div_i_start = 0;
            div_i_end = ext->vdiv_cnt + 1;
        }

        p1.y = 0 + y_ofs;
        p2.y = h + y_ofs;
        for(div_i = div_i_start; div_i <= div_i_end; div_i ++) {
            p1.x = (int32_t)((int32_t)w * div_i) / (ext->vdiv_cnt + 1);
            p1.x +=  x_ofs;
            if(div_i == div_i_start) p1.x += (style->line.width >> 1) + 1;  /*The first line might not be visible*/
            if(div_i == div_i_end) p1.x -= (style->line.width >> 1) + 1;  /*The last line might not be visible*/
            p2.x = p1.x;
            lv_draw_line(&p1, &p2, mask, style, opa_scale);
        }
	}
}

static void lv_chart_draw_line_ys(lv_obj_t * chart, const lv_area_t * mask)
{
	free_dpx_data();
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	uint16_t i;
	lv_point_t p1;
	lv_point_t p2;
	lv_coord_t w = lv_obj_get_width(chart);
	lv_coord_t h = lv_obj_get_height(chart);
	lv_coord_t x_ofs = chart->coords.x1;
	lv_coord_t y_ofs = chart->coords.y1;
	lv_coord_t y_tmp;
	lv_chart_series_t * ser;
//	lv_opa_t opa_scale = lv_obj_get_opa_scale(chart);
	lv_opa_t opa_scale = 255;
	lv_style_t style;
	lv_style_copy(&style, &lv_style_plain);
	style.line.opa = ext->series.opa;
	style.line.width = ext->series.width;

	/*Go through all data lines*/
	LL_READ_BACK(ext->series_ll, ser) {
		style.line.color = ser->color;
		//kcsdr_add
		style.line.opa = ser->opa;
		if(style.line.opa != LV_OPA_100)
		{
			lv_chart_series_opa = 1;
			lv_vdb_t * vdb_p_temp = lv_vdb_get();
			vdb_bk_copy_p.area.x1 = vdb_p_temp->area.x1;
			vdb_bk_copy_p.area.y1 = vdb_p_temp->area.y1;
			vdb_bk_copy_p.area.x2 = vdb_p_temp->area.x2;
			vdb_bk_copy_p.area.y2 = vdb_p_temp->area.y2;
			vdb_bk_copy_p.buf = (lv_color_t *) vdb_bk_copy_buff;
			memcpy ( vdb_bk_copy_p.buf, vdb_p_temp->buf, sizeof(uint8_t) * LV_VDB_SIZE_IN_BYTES);
		}
		else
			lv_chart_series_opa = 0;

		p1.x = 0 + x_ofs;
		p2.x = 0 + x_ofs;
//		y_tmp = (int32_t)((int32_t) ser->points[0] - ext->ymin) * h;
//		y_tmp = y_tmp / (ext->ymax - ext->ymin);
//		p2.y = h - y_tmp + y_ofs;

		lv_coord_t y_coord = (int32_t)(ext->ymax - ext->ymin) / lv_obj_get_height(chart);
		lv_coord_t diff_coord = (int32_t)(ext->ymax - ext->ymin) - y_coord;
		lv_coord_t dy_coord = y_coord * 2;

		if(ser->points[0] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[0] < (int32_t)ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (ser->points[0] - ext->ymin) * h;

		y_tmp = y_tmp / (ext->ymax - ext->ymin);
		p2.y = (int16_t)(h - y_tmp + y_ofs);// +0.5:rounding off


		for(i = 1; i < ext->point_cnt; i ++) {
			p1.x = p2.x;
			p1.y = p2.y;
			p2.x = ((w * i) / (ext->point_cnt - 1)) + x_ofs;

//			y_tmp = (int32_t)((int32_t) ser->points[i] - ext->ymin) * h;
//			y_tmp = y_tmp / (ext->ymax - ext->ymin);
//			p2.y = h - y_tmp + y_ofs;

			if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
			else if(ser->points[i] < (int32_t)ext->ymin + dy_coord) y_tmp = dy_coord * h;
			else y_tmp = (ser->points[i] - ext->ymin) * h;

//			if(y_tmp != 10701)
//			printf("y_tmp = %d;ser->points[i] = %f\n",y_tmp,ser->points[i]);

			y_tmp = y_tmp / (ext->ymax - ext->ymin);
			p2.y = (int16_t)(h - y_tmp + y_ofs);// +0.5:rounding off
//			if(p2.y != 137)
//			printf("p2.y = %d;lv_obj_get_height(chart)  = %d,y_ofs = %d\n",p2.y,h,y_ofs);

			lv_chart_limt_ys(&p1,&p2,h,y_ofs);

			lv_draw_line(&p1, &p2, mask, &style,opa_scale);
		}
		lv_chart_series_opa = 0;	//Clear before exit
	}
}

/**
 * Draw the data lines as lines on a chart
 * @param obj pointer to chart object
 */
static void lv_chart_draw_lines(lv_obj_t * chart, const lv_area_t * mask)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	switch(ext->user_type)
	{
		case LV_CHART_TYPE_LINE:lv_chart_draw_line_ys(chart,mask);break;
//		case LV_CHART_TYPE_COLUMN:lv_chart_draw_cols(chart,mask);break;
		case LV_CHART_TYPE_POINT:lv_chart_draw_points(chart,mask);break;
		case LV_CHART_TYPE_VERTICAL_LINE:lv_chart_draw_vertical_lines(chart,mask);break;
		case LV_CHART_TYPE_POINT_ONE:lv_chart_draw_points_one(chart,mask);break;
		case LV_CHART_TYPE_AREA:lv_chart_draw_line_ys(chart,mask);lv_chart_draw_areas(chart,mask);break;
		case LV_CHART_TYPE_DXP:lv_chart_draw_dpx(chart,mask);break;
		default:lv_chart_draw_line_ys(chart,mask);break;
	}
}

/*
 * 用户自定义刷新曲线的类型。。
 * LV_CHART_TYPE_LINE-》默认曲线
 * LV_CHART_TYPE_COLUMN-》切换为点
 * LV_CHART_TYPE_POINT-》切换为竖线
 * LV_CHART_TYPE_VERTICAL_LINE-》切换为曲线+竖线
 */
void lv_chart_change_type(lv_obj_t * chart,uint8_t type)
{
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	ext->user_type = type;
}

/**
 * Draw the data lines as points on a chart
 * @param chart pointer to chart object
 * @param mask mask, inherited from the design function
 */
static void lv_chart_draw_points(lv_obj_t * chart, const lv_area_t * mask)
{
	free_dpx_data();
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    uint16_t i;
    lv_area_t cir_a;
    lv_coord_t w = lv_obj_get_width(chart);
    lv_coord_t h = lv_obj_get_height(chart);
    lv_coord_t x_ofs = chart->coords.x1;
    lv_coord_t y_ofs = chart->coords.y1;
    int16_t y_tmp;
    lv_chart_series_t * ser;
    uint8_t series_cnt = 0;
    lv_style_t style_point;
    lv_style_copy(&style_point, &lv_style_plain);

    style_point.body.border.width = 0;
    style_point.body.empty = 0;
    style_point.body.radius = LV_RADIUS_CIRCLE;
    style_point.body.opa = ext->series.opa;
    style_point.body.radius = ext->series.width;

    int16_t y_coord = (ext->ymax - ext->ymin) / lv_obj_get_height(chart);
    int16_t diff_coord = (ext->ymax - ext->ymin) - y_coord;
    int16_t dy_coord = y_coord * 2;


	/*Go through all data lines*/
	LL_READ_BACK(ext->series_ll, ser) {
		style_point.body.main_color = ser->color;
		style_point.body.grad_color = ser->color;
//		style_point.body.grad_color = lv_color_mix(LV_COLOR_BLACK, ser->color, ext->series.dark);

	for(i = 0; i < ext->point_cnt; i ++) {
		cir_a.x1 = ((w * i) / (ext->point_cnt - 1)) + x_ofs;
		cir_a.x2 = cir_a.x1 + style_point.body.radius;
		cir_a.x1 -= style_point.body.radius;

	    if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[i] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (ser->points[i] - ext->ymin) * h;
//		y_tmp = (int32_t)((int32_t) ser->points[i] - ext->ymin) * h;
		y_tmp = y_tmp / (ext->ymax - ext->ymin);
		cir_a.y1 = (int16_t)(h - y_tmp + y_ofs);
		cir_a.y2 = cir_a.y1 + style_point.body.radius;
		cir_a.y1 -= style_point.body.radius;

//		cir_a.x2 = cir_a.x1;
//		cir_a.x1 = cir_a.x1 - 1;
//		cir_a.y2 = cir_a.y1;
//		cir_a.y1 = cir_a.y1 - 1;


//		cir_a.x1--;
//		cir_a.x2 = cir_a.x1;
//
//		cir_a.y1--;
//		cir_a.y2 = cir_a.y1;


//		printf("x1=%d,y1=%d,x2=%d,y2=%d,\n",cir_a.x1,cir_a.y1,cir_a.x2,cir_a.y2);
//		lv_draw_rect(&cir_a, mask, &style_point,lv_obj_get_opa_scale(chart));
		lv_chart_limt_ys_area(&cir_a,h,y_ofs);
		lv_draw_rect(&cir_a, mask, &style_point,255);
		}
		series_cnt++;
	}
}


/**
 * Draw the data lines as points on a chart
 * @param chart pointer to chart object
 * @param mask mask, inherited from the design function
 */
static void lv_chart_draw_points_one(lv_obj_t * chart, const lv_area_t * mask)
{
	free_dpx_data();
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
    uint16_t i;
    lv_area_t cir_a;
    lv_coord_t w = lv_obj_get_width(chart);
    lv_coord_t h = lv_obj_get_height(chart);
    lv_coord_t x_ofs = chart->coords.x1;
    lv_coord_t y_ofs = chart->coords.y1;
    int16_t y_tmp;
    lv_chart_series_t * ser;
    uint8_t series_cnt = 0;
    lv_style_t style_point;
    lv_style_copy(&style_point, &lv_style_plain);

//    style_point.body.border.width = 0;
    style_point.body.empty = 0;
//    style_point.body.radius = LV_RADIUS_CIRCLE;
//    style_point.body.opa = ext->series.opa;
//    style_point.body.radius = ext->series.width;
    style_point.body.radius = 0;

    int16_t y_coord = (ext->ymax - ext->ymin) / lv_obj_get_height(chart);
    int16_t diff_coord = (ext->ymax - ext->ymin) - y_coord;
    int16_t dy_coord = y_coord * 2;


	/*Go through all data lines*/
	LL_READ_BACK(ext->series_ll, ser) {
		style_point.body.main_color = ser->color;
//		style_point.body.grad_color = ser->color;
//		style_point.body.grad_color = lv_color_mix(LV_COLOR_BLACK, ser->color, ext->series.dark);

	for(i = 0; i < ext->point_cnt; i ++) {
		cir_a.x1 = ((w * i) / (ext->point_cnt - 1)) + x_ofs;
//		cir_a.x2 = cir_a.x1 + style_point.body.radius;
//		cir_a.x1 -= style_point.body.radius;

	    if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[i] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (ser->points[i] - ext->ymin) * h;
//		y_tmp = (int32_t)((int32_t) ser->points[i] - ext->ymin) * h;
		y_tmp = y_tmp / (ext->ymax - ext->ymin);
		cir_a.y1 = (int16_t)(h - y_tmp + y_ofs + 0.5);
//		cir_a.y2 = cir_a.y1 + style_point.body.radius;
//		cir_a.y1 -= style_point.body.radius;

//		cir_a.x2 = cir_a.x1;
//		cir_a.x1 = cir_a.x1 - 1;
//		cir_a.y2 = cir_a.y1;
//		cir_a.y1 = cir_a.y1 - 1;


//		cir_a.x1--;
		cir_a.x2 = cir_a.x1;

//		cir_a.y1--;
		cir_a.y2 = cir_a.y1;


//		printf("x1=%d,y1=%d,x2=%d,y2=%d,\n",cir_a.x1,cir_a.y1,cir_a.x2,cir_a.y2);
//		lv_draw_rect(&cir_a, mask, &style_point,lv_obj_get_opa_scale(chart));
		lv_chart_limt_ys_area(&cir_a,h,y_ofs);
		lv_draw_rect_point_ys(&cir_a, mask, style_point.body.main_color);
		}
		series_cnt++;
//		printf("series_cnt = %d\n",series_cnt);
	}
}




/**
 * Draw the data lines as columns on a chart
 * @param chart pointer to chart object
 * @param mask mask, inherited from the design function
 */
static void lv_chart_draw_cols(lv_obj_t * chart, const lv_area_t * mask)
{
	free_dpx_data();
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	uint16_t i;
	lv_area_t col_a;
	lv_area_t col_mask;
	bool mask_ret;
	lv_coord_t w = lv_obj_get_width(chart);
	lv_coord_t h = lv_obj_get_height(chart);
	int32_t y_tmp;
	lv_chart_series_t * ser;
	lv_style_t rects;
	lv_coord_t col_w = w / ((ext->series.num + 1) * ext->point_cnt); /* Suppose + 1 series as separator*/
	lv_coord_t x_ofs = col_w / 2; /*Shift with a half col.*/

	lv_style_copy(&rects, &lv_style_plain);
	rects.body.border.width = 0;
	rects.body.empty = 0;
	rects.body.radius = 0;
//	rects.body.opa = ext->series.opa;
	rects.body.opa = 255;
//	rects.line.color = LV_COLOR_GREEN;
//	rects.body.grad_color = LV_COLOR_GREEN;
//	rects.body.main_color = LV_COLOR_GREEN;

	col_a.y2 = chart->coords.y2;

	lv_coord_t x_act;

	int32_t y_coord = (int32_t)(ext->ymax - ext->ymin) / lv_obj_get_height(chart);
	int32_t diff_coord = (int32_t)(ext->ymax - ext->ymin) - y_coord;
	int32_t dy_coord = y_coord * 2;

	/*Go through all points*/
    for(i = 0; i < ext->point_cnt; i ++) {
        x_act = (int32_t)((int32_t) w * i) / ext->point_cnt;
        x_act += chart->coords.x1 + x_ofs;

        /*Draw the current point of all data line*/
        LL_READ_BACK(ext->series_ll, ser) {
            rects.body.main_color = ser->color;
            rects.body.grad_color = ser->color;
//            rects.body.grad_color = lv_color_mix(LV_COLOR_BLACK, ser->color, ext->series.dark);
            col_a.x1 = x_act;
            col_a.x2 = col_a.x1 + col_w;
            x_act += col_w;

			if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
			else if(ser->points[i] < (int32_t)ext->ymin + dy_coord) y_tmp = dy_coord * h;
			else y_tmp = (ser->points[i] - ext->ymin) * h;

//            y_tmp = (int32_t)((int32_t) ser->points[i] - ext->ymin) * h;
            y_tmp = y_tmp / (ext->ymax - ext->ymin);
            col_a.y1 = (int16_t)(h - y_tmp + chart->coords.y1 + 0.5);

            mask_ret = lv_area_intersect(&col_mask, mask, &col_a);
            if(mask_ret != false) {
//                lv_draw_rect(&chart->coords, &col_mask, &rects, lv_obj_get_opa_scale(chart));
                lv_draw_rect(&chart->coords, &col_mask, &rects, 255);
            }
        }
	}
}

/**
 * Draw the data lines as vertical lines on a chart if there is only 1px between point
 * @param obj pointer to chart object
 */
static void lv_chart_draw_vertical_lines(lv_obj_t * chart, const lv_area_t * mask)
{
	free_dpx_data();
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);

    uint16_t i;
    lv_point_t p1;
    lv_point_t p2;
    lv_coord_t w = lv_obj_get_width(chart);
    lv_coord_t h = lv_obj_get_height(chart);
    lv_coord_t x_ofs = chart->coords.x1;
    lv_coord_t y_ofs = chart->coords.y1;
    int32_t y_tmp;
    lv_chart_series_t * ser;
//    lv_opa_t opa_scale = lv_obj_get_opa_scale(chart);
    lv_opa_t opa_scale = 255;
    lv_style_t style;
    lv_style_copy(&style, &lv_style_plain);
    style.line.opa = ext->series.opa;
    style.line.width = ext->series.width;

    int32_t y_coord = (int32_t)(ext->ymax - ext->ymin) / lv_obj_get_height(chart);
    int32_t diff_coord = (int32_t)(ext->ymax - ext->ymin) - y_coord;
    int32_t dy_coord = y_coord * 2;

    /*Go through all data lines*/
    LL_READ_BACK(ext->series_ll, ser) {
        style.line.color = ser->color;
        p1.x = 0 + x_ofs;
        p2.x = 0 + x_ofs;
        y_tmp = (int32_t)((int32_t) ser->points[0] - ext->ymin) * h;
        y_tmp = y_tmp / (ext->ymax - ext->ymin);
        p1.y = LV_COORD_MIN;
        p2.y = h - y_tmp + y_ofs;

        if(ext->point_cnt == w)
        {
            for(i = 0; i < ext->point_cnt; i++)
            {

				if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
				else if(ser->points[i] < (int32_t)ext->ymin + dy_coord) y_tmp = dy_coord * h;
				else y_tmp = (ser->points[i] - ext->ymin) * h;
//                y_tmp = (int32_t)((int32_t) ser->points[i] - ext->ymin) * h;
                y_tmp = y_tmp / (ext->ymax - ext->ymin);
                p2.y = (int16_t)(h - y_tmp + y_ofs + 0.5);
                if(p1.y == p2.y)
                {
                    p2.x++;
                }
                lv_draw_line(&p1, &p2, mask, &style, opa_scale);
//                lv_draw_line(&p1, &p2, mask, &style, 255);

                p2.x = ((w * i) / (ext->point_cnt - 1)) + x_ofs;
                p1.x = p2.x;
                p1.y = p2.y;
            }
        }
        else
        {
            for(i = 1; i < ext->point_cnt; i ++) {
                p1.x = p2.x;
                p1.y = p2.y;

                p2.x = ((w * i) / (ext->point_cnt - 1)) + x_ofs;

                if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
				else if(ser->points[i] < (int32_t)ext->ymin + dy_coord) y_tmp = dy_coord * h;
				else y_tmp = (ser->points[i] - ext->ymin) * h;

//                y_tmp = (int32_t)((int32_t) ser->points[i] - ext->ymin) * h;
                y_tmp = y_tmp / (ext->ymax - ext->ymin);
                p2.y = (int16_t)(h - y_tmp + y_ofs + 0.5);

                if(ser->points[i - 1] >= 0 && ser->points[i] >= 0)
                {
                    lv_draw_line(&p1, &p2, mask, &style, opa_scale);
//                	lv_draw_line(&p1, &p2, mask, &style, 255);
                }
            }
        }
    }
}


/**
 * Draw the data lines as areas on a chart
 * @param obj pointer to chart object
 */
extern lv_chart_series_t * apprecv_return_lineser_ptr(void);
static void lv_chart_draw_areas(lv_obj_t * chart, const lv_area_t * mask)
{
	free_dpx_data();
    lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);

    uint16_t i;
    lv_point_t p1;
    lv_point_t p2;
    lv_coord_t w     = lv_obj_get_width(chart);
    lv_coord_t h     = lv_obj_get_height(chart);
    lv_coord_t x_ofs = chart->coords.x1;
    lv_coord_t y_ofs = chart->coords.y1;
    int32_t y_tmp;
    lv_coord_t p_prev;
    lv_coord_t p_act;
    lv_chart_series_t * ser;
//    lv_opa_t opa_scale = lv_obj_get_opa_scale(chart);
    lv_style_t style;
    lv_style_copy(&style, &lv_style_plain);

    /*Go through all data lines*/
    LL_READ_BACK(ext->series_ll, ser)
    {
		if((ser != apprecv_return_lineser_ptr()) && (apprecv_return_lineser_ptr() != NULL))
		{
			continue;
		}
        lv_coord_t start_point = 0;
        style.body.main_color  = ser->color;
        style.body.grad_color  = ser->color;
        style.body.opa         = ext->series.opa;

        p2.x = 0 + x_ofs;

        p_prev = start_point;
        y_tmp  = (int32_t)((int32_t)ser->points[p_prev] - ext->ymin) * h;
        y_tmp  = y_tmp / (ext->ymax - ext->ymin);
        p2.y   = h - y_tmp + y_ofs;

        for(i = 1; i < ext->point_cnt; i++) {
            p1.x = p2.x;
            p1.y = p2.y;

            p_act = (start_point + i) % ext->point_cnt;
            p2.x  = ((w * i) / (ext->point_cnt - 1)) + x_ofs;

            y_tmp = (int32_t)((int32_t)ser->points[p_act] - ext->ymin) * h;
            y_tmp = y_tmp / (ext->ymax - ext->ymin);
            p2.y  = h - y_tmp + y_ofs;

            if(ser->points[p_prev] != LV_CHART_POINT_DEF && ser->points[p_act] != LV_CHART_POINT_DEF) {
                lv_point_t triangle_points[3];
                triangle_points[0]   = p1;
                triangle_points[1]   = p2;
                triangle_points[2].x = p1.x;
                triangle_points[2].y = chart->coords.y2;
                lv_draw_triangle(triangle_points, mask, ser->color);
                triangle_points[2].x = p2.x;
                triangle_points[0].y = chart->coords.y2;
                lv_draw_triangle(triangle_points, mask,ser->color);
            }
            p_prev = p_act;
        }
    }
}
extern lv_chart_series_t * apprecv_return_sqlser_ptr(void);
extern lv_chart_series_t * apprecv_return_maxHoldser_ptr(void);
static void lv_chart_draw_line_for_lev_sql(lv_obj_t * chart, const lv_area_t * mask)
{
	if(apprecv_return_sqlser_ptr() == NULL)
	{
		return;
	}
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	uint16_t i;
	lv_point_t p1;
	lv_point_t p2;
	lv_coord_t w = lv_obj_get_width(chart);
	lv_coord_t h = lv_obj_get_height(chart);
	lv_coord_t x_ofs = chart->coords.x1;
	lv_coord_t y_ofs = chart->coords.y1;
	int16_t y_tmp;
	lv_chart_series_t * ser;
	lv_opa_t opa_scale = 255;
	lv_style_t style;
	lv_style_copy(&style, &lv_style_plain);
	style.line.opa = ext->series.opa;
	style.line.width = ext->series.width;

	/*Go through all data lines*/
	LL_READ_BACK(ext->series_ll, ser) {

		if(ser != apprecv_return_sqlser_ptr())
		{
			continue;
		}
		style.line.color = ser->color;

		p1.x = 0 + x_ofs;
		p2.x = 0 + x_ofs;

		int16_t y_coord = (ext->ymax - ext->ymin) / lv_obj_get_height(chart);
		int16_t diff_coord = (ext->ymax - ext->ymin) - y_coord;
		int16_t dy_coord = y_coord * 2;

		if(ser->points[0] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[0] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (int16_t)((int16_t)ser->points[0] - ext->ymin) * h;


		y_tmp = y_tmp / (ext->ymax - ext->ymin);
		p2.y = (int16_t)(h - y_tmp + y_ofs);// +0.5:rounding off


		for(i = 1; i < ext->point_cnt; i ++) {
			p1.x = p2.x;
			p1.y = p2.y;
			p2.x = ((w * i) / (ext->point_cnt - 1)) + x_ofs;

			if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
			else if(ser->points[i] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
			else y_tmp = (ser->points[i] - ext->ymin) * h;

			y_tmp = y_tmp / (ext->ymax - ext->ymin);
			p2.y = (int16_t)(h - y_tmp + y_ofs);// +0.5:rounding off
			lv_chart_limt_ys(&p1,&p2,h,y_ofs);
			lv_draw_line(&p1, &p2, mask, &style,opa_scale);
		}
	}
}


static void lv_chart_draw_line_for_maxHold(lv_obj_t * chart, const lv_area_t * mask)
{
	if(apprecv_return_maxHoldser_ptr() == NULL)
	{
		return;
	}
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	uint16_t i;
	lv_point_t p1;
	lv_point_t p2;
	lv_coord_t w = lv_obj_get_width(chart);
	lv_coord_t h = lv_obj_get_height(chart);
	lv_coord_t x_ofs = chart->coords.x1;
	lv_coord_t y_ofs = chart->coords.y1;
	int16_t y_tmp;
	lv_chart_series_t * ser;
	lv_opa_t opa_scale = 255;
	lv_style_t style;
	lv_style_copy(&style, &lv_style_plain);
	style.line.opa = ext->series.opa;
	style.line.width = ext->series.width;
	/*Go through all data lines*/
	LL_READ_BACK(ext->series_ll, ser) {

		if(ser != apprecv_return_maxHoldser_ptr())
		{
			continue;
		}
		style.line.color = ser->color;

		p1.x = 0 + x_ofs;
		p2.x = 0 + x_ofs;

		int16_t y_coord = (ext->ymax - ext->ymin) / lv_obj_get_height(chart);
		int16_t diff_coord = (ext->ymax - ext->ymin) - y_coord;
		int16_t dy_coord = y_coord * 2;

		if(ser->points[2] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[2] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (int16_t)((int16_t)ser->points[2] - ext->ymin) * h;


		y_tmp = y_tmp / (ext->ymax - ext->ymin);
		p2.y = (int16_t)(h - y_tmp + y_ofs);// +0.5:rounding off


		for(i = 1; i < ext->point_cnt; i ++) {
			p1.x = p2.x;
			p1.y = p2.y;
			p2.x = ((w * i) / (ext->point_cnt - 1)) + x_ofs;
//			if( i == 1 || i == 2 || i == 3 || i == 4)
//			printf("p2.y = %d\n",p2.y);
			if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
			else if(ser->points[i] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
			else y_tmp = (ser->points[i] - ext->ymin) * h;

			y_tmp = y_tmp / (ext->ymax - ext->ymin);
			p2.y = (int16_t)(h - y_tmp + y_ofs);// +0.5:rounding off
			lv_chart_limt_ys(&p1,&p2,h,y_ofs);
			lv_draw_line(&p1, &p2, mask, &style,opa_scale);
		}
	}
}

static lv_coord_t w;
static lv_coord_t h;
extern lv_color_int_t dpx_colordis[1505];
extern uint16_t dpx_color_dislen;
extern uint16_t dpx_color_index;
extern uint16_t dpx_color_width;
extern uint16_t dpx_diff;
//extern bool dpx_clear_enable;
#define DPX_ADD_START_NUM 2
extern uint16_t dpx_min_color;
#include <pthread.h>
static pthread_mutex_t getdpx_lock = PTHREAD_MUTEX_INITIALIZER;

#define USE_OLD_DPX

void lv_dpx_clear(void)
{
	pthread_mutex_lock(&getdpx_lock);
	int index = 0;
	for(index = 0;index < w * h; index++)
	{
		DPX_data[index] = 0;
	}
	pthread_mutex_unlock(&getdpx_lock);
}
//static uint8_t frame_clear = 0;
//uint8_t DPX_
void lv_chart_draw_dpx_refresh(lv_obj_t * chart)
{
	if(w !=lv_obj_get_width(chart) || h != lv_obj_get_height(chart))
	{
		w = lv_obj_get_width(chart);
		h = lv_obj_get_height(chart);
		free_dpx_data();
		memset(DPX_data,0,sizeof(int) * w * h);
	}
	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	uint16_t i, j;
	lv_area_t cir_a;
//	lv_coord_t y_ofs = chart->coords.y1 + 1;

	uint16_t y_tmp;
	lv_chart_series_t * ser;

	uint16_t diff_coord_temp = (uint16_t)(ext->ymax - ext->ymin);
	uint16_t y_coord = diff_coord_temp / lv_obj_get_height(chart);
	uint16_t diff_coord = diff_coord_temp  - y_coord;
	uint16_t dy_coord = y_coord * 2;

	ser = apprecv_return_lineser_ptr();
	dpx_frame_count++;
#ifdef USE_OLD_DPX
	for(i = 0; i < ext->point_cnt; i++)
	{
		cir_a.x1 = ((w * i) / (ext->point_cnt - 1)) + 0;
		if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[i] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (ser->points[i] - ext->ymin) * h;
		y_tmp = y_tmp / diff_coord_temp;
		cir_a.y1 = (int16_t)(h - y_tmp);

		if(cir_a.y1 < 1)cir_a.y1 = 1;
		if(cir_a.x1 < 1)cir_a.x1 = 1;
		if(cir_a.y1 > h - 1)cir_a.y1 = h - 1;
		if(cir_a.x1 > w - 1)cir_a.x1 = w - 1;

//		printf("ALL_ptr = %d,w=%d,h = %d,x=%d,y=%d\n",(w * cir_a.y1 + cir_a.x1),w,h,cir_a.x1,cir_a.y1);

		if((DPX_data[ w * (cir_a.y1 - 1) + (cir_a.x1 - 1)]) < dpx_color_width - dpx_min_color)
		{
			DPX_data[ w * (cir_a.y1 - 1) + (cir_a.x1 - 1)]+=dpx_color_index;
		}
		else if((DPX_data[ w * (cir_a.y1 - 1) + (cir_a.x1 - 1)]) < dpx_color_dislen - 1)
		{
			DPX_data[ w * (cir_a.y1 - 1) + (cir_a.x1 - 1)]+=dpx_diff;
		}
	}
#else
	for(i = 0; i < ext->point_cnt - 1; i++)
	{
		cir_a.x1 = ((w * i) / (ext->point_cnt - 1)) + 0;
		if(ser->points[i] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[i] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (ser->points[i] - ext->ymin) * h;
		y_tmp = y_tmp / diff_coord_temp;
		cir_a.y1 = (int16_t)(h - y_tmp);

		if(cir_a.y1 < 1)cir_a.y1 = 1;
		if(cir_a.x1 < 1)cir_a.x1 = 1;
		if(cir_a.y1 > h - 1)cir_a.y1 = h - 1;
		if(cir_a.x1 > w - 1)cir_a.x1 = w - 1;

		j = i + 1;
		cir_a.x2 = ((w * j) / (ext->point_cnt - 1));
		if(ser->points[j] > ext->ymax - y_coord) y_tmp = diff_coord * h;
		else if(ser->points[j] < ext->ymin + dy_coord) y_tmp = dy_coord * h;
		else y_tmp = (ser->points[j] - ext->ymin) * h;
		y_tmp = y_tmp / (ext->ymax - ext->ymin);
		cir_a.y2 = (int16_t)(h - y_tmp);

		if(cir_a.y2 < 1)cir_a.y2 = 1;
		if(cir_a.x2 < 1)cir_a.x2 = 1;
		if(cir_a.y2 > h - 1)cir_a.y2 = h - 1;
		if(cir_a.x2 > w - 1)cir_a.x2 = w - 1;

		int16_t dx;					//直线X轴差值
		int16_t dy;					//直线Y轴差值
		int8_t	dy_sym;			//Y轴增长方向
		uint16_t dx_x2;
		uint16_t dy_x2;
		int16_t di;
		uint16_t y0 = cir_a.y1;
		uint16_t y1 = cir_a.y2;

		uint16_t x0 = cir_a.x1;
		uint16_t x1 = cir_a.x2;

		dx=cir_a.x2-cir_a.x1;
		dy=cir_a.y2-cir_a.y1;
		if(dy > 3 || dy < -3)
		{

#define base_add_index 3
#define full_add_index 1

		//如果Y轴差值为正,其增长方向为正方向
		if(dy>0){dy_sym=1;}
		else if(dy<0){dy_sym=-1;}

		//赋予矢量
			dy=dy_sym*dy;
			dx_x2=dx*2;
			dy_x2=dy*2;
			/*********使用Bresenham法画直线************/
			if(dx>=dy)
			{
				di = dy_x2 - dx;
				while(x0!=x1)
				{
					if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_width - dpx_min_color)
					{
						if(x0 == cir_a.x1 && y0 == cir_a.y1)
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_color_index;
						else
						{
							(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=base_add_index;
						}
					}
					else if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_dislen - 1)
					{
						if(x0 == cir_a.x1 && y0 == cir_a.y1)
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_diff;
						else
						{
							(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=full_add_index;
						}
					}
					x0+=1;
					if(di<0)		di+=dy_x2;
					else				{di+=(dy_x2-dx_x2);y0+=dy_sym;}
				}
				if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_width - dpx_min_color)
				{
					if(x0 == cir_a.x1 && y0 == cir_a.y1)
					(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_color_index;
					else
					{
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=base_add_index;
					}
				}
				else if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_dislen - 1)
				{
					if(x0 == cir_a.x1 && y0 == cir_a.y1)
					(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_diff;
					else
					{
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=full_add_index;
					}
				}
			}
			else
			{
				di = dx_x2 - dy;
				while(y0!=y1)
				{
					if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_width - dpx_min_color)
					{
						if(x0 == cir_a.x1 && y0 == cir_a.y1)
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_color_index;
						else
						{
							(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=base_add_index;
						}
					}
					else if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_dislen - 1)
					{
						if(x0 == cir_a.x1 && y0 == cir_a.y1)
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_diff;
						else
						{
							(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=full_add_index;
						}
					}
					y0+=dy_sym;
					if(di<0)				di+=dx_x2;
					else						{di+=(dx_x2-dy_x2);x0+=1;}
				}
				if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_width - dpx_min_color)
				{
					if(x0 == cir_a.x1 && y0 == cir_a.y1)
					(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_color_index;
					else
					{
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=base_add_index;
					}
				}
				else if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_dislen - 1)
				{
					if(x0 == cir_a.x1 && y0 == cir_a.y1)
					(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_diff;
					else
					{
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=full_add_index;
					}
				}
			}

			}
			else
			{
				if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_width - dpx_min_color)
				{
					if(x0 == cir_a.x1 && y0 == cir_a.y1)
					(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_color_index;
					else
					{
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=base_add_index;
					}
				}
				else if((DPX_data + w * (y0 - 1) + (x0 - 1))->deep < dpx_color_dislen - 1)
				{
					if(x0 == cir_a.x1 && y0 == cir_a.y1)
					(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=dpx_diff;
					else
					{
						(DPX_data + w * (y0 - 1) + (x0 - 1))->deep+=full_add_index;
					}
				}
			}



	}
#endif
    if(dpx_frame_count > DPX_ADD_START_NUM)
	{
        dpx_att += dpx_diff;

        // int index = w * h - 1;
        // while(index >= 0)
        // {
        //     if(DPX_data[index] > 0)
        //     DPX_data[index] -= dpx_diff;
        //     --index;
        // }
    }

	if(dpx_frame_count > DPX_ADD_START_NUM)
	{
		dpx_frame_count--;
	}
}

extern uint8_t dpx_colorline_onoff;
extern uint8_t dpx_peakline_onoff;
float dpx_maxHoldBuf[800];
static void lv_chart_draw_dpx(lv_obj_t * chart, const lv_area_t * mask)
{
	uint8_t opa_dpx = LV_OPA_100;
	lv_area_t cir_a;
	lv_coord_t x_ofs = chart->coords.x1 + 1;
	lv_coord_t y_ofs = chart->coords.y1 + 1;

	if(NULL != apprecv_return_sqlser_ptr())
	{
		lv_chart_draw_line_for_lev_sql(chart,mask);
	}

	lv_coord_t max_deep = 0;
	int index = 0;
	for(index = 0;index < w * h; index++)
	{
        DPX_data[index] -= dpx_att;
        if(DPX_data[index] < 0)
        {
            DPX_data[index] = 0;
        }
        else
        {
            if(DPX_data[index] > max_deep)
            {
                max_deep = DPX_data[index];
            }
            if(DPX_data[index] > dpx_diff)
            {
                cir_a.x1 = index%w + x_ofs;
                cir_a.y1 = index/w + y_ofs;
    //			cir_a.x2 = cir_a.x1;
    //			cir_a.y2 = cir_a.y1;
    //			printf("x1 = %d ;y1 = %d\n",cir_a.x1,cir_a.y1);
                lv_color_t color;
                if(DPX_data[index] + dpx_min_color >= dpx_color_dislen)
                {
                    DPX_data[index] = dpx_color_dislen - dpx_min_color - 1;
                }
                color.full = dpx_colordis[DPX_data[index] + dpx_min_color];
    //			lv_chart_limt_ys_area(&cir_a,h,y_ofs - 1);
                lv_draw_rect_point_ys(&cir_a, mask, color);
            }
        }
	}
    dpx_att = 0;

	lv_chart_ext_t * ext = lv_obj_get_ext_attr(chart);
	lv_point_t p1;
	lv_point_t p2;
	lv_style_t style;

	if(dpx_peakline_onoff == 1)
	{
		lv_style_copy(&style, &lv_style_plain);
		style.line.opa = 255;
		style.line.width = 1;
		style.line.color = LV_COLOR_CYAN;
		p1.x = x_ofs;
		p1.y = y_ofs;
		p2.x = x_ofs;
		p2.y = y_ofs;
		int i = 0;
		int t = 0;
		for(t = 0;t < h;t++)
		{
			if(DPX_data[w * t] > 0)
			{
				p2.y = t + y_ofs;
				p2.x = i + x_ofs;
				goto NOW;
			}
		}
		NOW:
//		printf("h = %d;w = %d \n",h,w);
		for(uint16_t i = 0; i < ext->point_cnt - 1; i++) {
			p1.x = p2.x;
			p1.y = p2.y;
			p2.x = i + x_ofs;;
			for(uint16_t t = 0;t < h;t++)
			{
//				printf("w * (t - 1) + i - 1 = %d;i= %d,t= %d,w=%d\n",w * (t - 1) + i - 1,i,t,w);
				if(DPX_data[ w * t + i] > 0)
				{
					p2.y = t+ y_ofs;;
					break;
				}
			}
			lv_draw_line(&p1, &p2, mask, &style,255);
		}
	}

	if(NULL != apprecv_return_maxHoldser_ptr())
	{
		lv_chart_draw_line_for_maxHold(chart,mask);
	}



	if(dpx_colorline_onoff == 1)
	{
		lv_coord_t diff_deep = max_deep - 200;
		lv_coord_t color_deep  = max_deep + dpx_min_color - 100;
		if(diff_deep < 100)
		{
			diff_deep = 100;
		}

		if(color_deep < 1)
		{
			color_deep = 1;
		}

		lv_style_copy(&style, &lv_style_plain);
		style.line.opa = opa_dpx;
		style.line.width = 1;
	//	style.line.color = LV_COLOR_SILVER;
		style.line.color.full = dpx_colordis[color_deep];
		p1.x = x_ofs;
		p1.y = y_ofs;
		p2.x = x_ofs;
		p2.y = y_ofs;
		int i = 0;
		int t = 0;
//		bool empty = false;
		for(i = 0; i < ext->point_cnt - 1; i ++) {
			for(t = 0;t < h;t++)
			{
				if(DPX_data[ + w * t + i] >= diff_deep)
				{
					p2.y = t + y_ofs;
					p2.x = i + x_ofs;
					goto NOW1;
				}
			}
		}
		NOW1:
		for(i = 0; i < ext->point_cnt - 1; i ++) {
			p1.x = p2.x;
			p1.y = p2.y;
			p2.x = i + x_ofs;
			for(t = 0;t < h;t++)
			{
				if(DPX_data[ w * t + i] >= diff_deep)
				{
					p2.y = t + y_ofs;
					break;
				}
			}
			if(t == h)
			{
				continue;
			}
			lv_draw_line(&p1, &p2, mask, &style,opa_dpx);
		}
	}

}
#endif
