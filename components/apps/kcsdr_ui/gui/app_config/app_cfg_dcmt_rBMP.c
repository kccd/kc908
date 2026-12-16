#include "../common/ui_text_fit.h"
#include "app_cfg_dcmt_basic.h"
#include <png.h>
#define PNG_BYTES_TO_CHECK 4
static lv_img_dsc_t* dcmtPngImg = NULL;
static lv_style_t dcmtPngImg_style;
static lv_style_t dcmtPngImgName_style;
static lv_obj_t * dcmtPngImg_Bck_obj = NULL;
static lv_obj_t * dcmtPngImg_obj = NULL;
static lv_obj_t * dcmt_NameBck_obj = NULL;
static lv_obj_t * dcmt_NameName_obj = NULL;
extern bool cfg_dcmt_enter_png;
extern void cfg_dcmt_MenuBut_return(void);
static int dcmtPngReadAdd(void * param);
static int dcmtPngReadSub(void * param);

static unsigned char *pucImageBuffer = NULL;
static int dcmtOpenPngExit(void* param)
{
	if(dcmtPngImg_Bck_obj != NULL)
	{
		lv_obj_del(dcmtPngImg_Bck_obj);
		dcmtPngImg_Bck_obj = NULL;
	}

	if(dcmtPngImg != NULL){
		free(dcmtPngImg);
		dcmtPngImg = NULL;
	}

	if(pucImageBuffer != NULL)
	{
		free(pucImageBuffer);
		pucImageBuffer = NULL;
	}

	cfg_dcmt_MenuBut_return();
	cfg_dcmt_enter_png = false;
	return 0;
}
void cfg_dcmt_png_exit(void)
{
	dcmtOpenPngExit(NULL);
}
static void dcmtPngButton(void)
{
    /******************refresh  button****************/
	config_Modifybutton(&Str_configMainMenuVFO.key1,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key2,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key3,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key4,"--",NULL,NULL);
	config_Modifybutton(&Str_configMainMenuVFO.key5,config_cp_lan_back[str_config.en_lan][APP_CONFIG_NAME],dcmtOpenPngExit,NULL);

	cfg_menustrinit(&configdigitalbutton.Add,KEY_NOR_ADD_DOWN,KEY_NOR_ADD_LONG,KEY_NOR_ADD_CONTINUE,KEY_MUX_ADD_DOWN,
			dcmtPngReadAdd,dcmtPngReadAdd,dcmtPngReadAdd,dcmtPngReadAdd);
	cfg_menustrinit(&configdigitalbutton.Sub,KEY_NOR_SUB_DOWN,KEY_NOR_SUB_LONG,KEY_NOR_SUB_CONTINUE,KEY_MUX_SUB_DOWN,
			dcmtPngReadSub,dcmtPngReadSub,dcmtPngReadSub,dcmtPngReadSub);
	config_menustrinit(&configdigitalbutton.Enter,KEY_NOR_ENTER_DOWN,NULL);
}
static void dcmt_createPngName(char * Name)
{
   lv_style_copy(&dcmtPngImgName_style, &lv_style_plain);
   dcmtPngImgName_style.body.opa = LV_OPA_COVER;
   dcmtPngImgName_style.body.grad_color = LV_COLOR_MAKE(0x00, 0x00, 0xFF);
   dcmtPngImgName_style.body.main_color = LV_COLOR_MAKE(0x00, 0x00, 0xFF);
   dcmtPngImgName_style.text.color = LV_COLOR_MAKE(0xFF, 0xFF, 0xFF);

	dcmt_NameBck_obj = lv_obj_create(dcmtPngImg_obj,NULL);
	lv_obj_set_style(dcmt_NameBck_obj, &dcmtPngImgName_style);
	lv_coord_t width = lv_obj_get_width(dcmtPngImg_obj);
	if (width > 780) width = 780;
	lv_obj_set_size(dcmt_NameBck_obj, width, 30);
	lv_obj_align(dcmt_NameBck_obj ,dcmtPngImg_obj,LV_ALIGN_IN_TOP_MID,0,0);

	dcmt_NameName_obj = lv_label_create(dcmt_NameBck_obj,NULL);
	lv_obj_set_style(dcmt_NameName_obj, &dcmtPngImgName_style);
	ui_file_label(dcmt_NameName_obj, Name, width);
    lv_coord_t needed = lv_obj_get_width(dcmt_NameName_obj) + 4;
    if (needed < 300) needed = 300;
    if (needed < width) {
        lv_obj_set_width(dcmt_NameBck_obj, needed);
        lv_obj_align(dcmt_NameBck_obj, dcmtPngImg_obj, LV_ALIGN_IN_TOP_MID, 0, 0);
    }
	lv_obj_align(dcmt_NameName_obj ,dcmt_NameBck_obj,LV_ALIGN_IN_LEFT_MID,0,0);
}
static void cfg_dcmt_open_png(unsigned char *pucImageBuffer,int iWidth, int iHeight)
{
	int WF_X = iWidth;
	int WF_Y = iHeight;
   if(dcmtPngImg != NULL) free(dcmtPngImg);
   dcmtPngImg = (lv_img_dsc_t*)malloc(sizeof(lv_img_dsc_t));
   memset(dcmtPngImg,0,sizeof(lv_img_dsc_t));
   dcmtPngImg->data = pucImageBuffer;
   dcmtPngImg->header.w = WF_X;    /*Image width in pixel count*/
   dcmtPngImg->header.h = WF_Y;    /*Image height in pixel count*/

   dcmtPngImg->header.always_zero = 0;
   dcmtPngImg->data_size = WF_X * WF_Y * LV_COLOR_SIZE / 8;
   dcmtPngImg->header.cf = LV_IMG_CF_TRUE_COLOR;

   lv_style_copy(&dcmtPngImg_style, &lv_style_plain);
   dcmtPngImg_style.body.opa = LV_OPA_COVER;

   if(dcmtPngImg_Bck_obj != NULL)
   {
	   lv_obj_del(dcmtPngImg_Bck_obj);
	   dcmtPngImg_Bck_obj = NULL;
   }

   dcmtPngImg_Bck_obj = lv_obj_create(lv_scr_act(),NULL);
   lv_obj_set_pos(dcmtPngImg_Bck_obj,0,0);
   lv_obj_set_size(dcmtPngImg_Bck_obj,800,450);


   dcmtPngImg_obj = lv_img_create(dcmtPngImg_Bck_obj,NULL);
   lv_obj_set_pos(dcmtPngImg_obj,0,0);
   lv_obj_set_size(dcmtPngImg_obj,WF_X,WF_Y);
   lv_img_set_src(dcmtPngImg_obj,dcmtPngImg);
   lv_img_set_style(dcmtPngImg_obj, &dcmtPngImg_style);
   dcmtPngButton();
}
uint8_t cfg_dcmt_read_png(char * path,char*filename,uint8_t style)
{
	#define FALSE false
	#define TRUE true
//	printf_str("%s\n",path);
//	printf_str("%s\n",filename);
	FILE *fp = NULL;
	uint8_t bGetImageData = 0;//等于0,则打开失败，等于1 打开成功 等于2 打开失败，但是申请了动态内存
	do{
		png_structp png_ptr;
		png_infop info_ptr;
		png_bytep* row_pointers;
		char buf[PNG_BYTES_TO_CHECK];
		int iWidth, iHeight, iIndexX, iIndexY, iTemp, iColorType;
//		unsigned char *pucImageBuffer = NULL;
		fp = fopen(path, "rb");
		if(fp == NULL)
		{
			break;
		}

		png_ptr = png_create_read_struct(PNG_LIBPNG_VER_STRING, 0, 0, 0);
		info_ptr = png_create_info_struct(png_ptr);

		setjmp(png_jmpbuf(png_ptr));

		iTemp = fread(buf, 1, PNG_BYTES_TO_CHECK, fp);
		if(iTemp < PNG_BYTES_TO_CHECK)
		{
			break;
		}

		iTemp = png_sig_cmp((png_bytep)buf, (png_size_t)0, PNG_BYTES_TO_CHECK);
		if(iTemp != 0)
		{
			break;
		}

		rewind(fp);
		png_init_io(png_ptr, fp);
		png_read_png(png_ptr, info_ptr, PNG_TRANSFORM_EXPAND, 0);

		iColorType = png_get_color_type(png_ptr, info_ptr);
		iWidth = png_get_image_width(png_ptr, info_ptr);
		iHeight = png_get_image_height(png_ptr, info_ptr);
		row_pointers = png_get_rows(png_ptr, info_ptr);
//      printf_str("===>[%s, %d]%d %d %d\n", __FUNCTION__, __LINE__, iWidth, iHeight, iColorType);
		if(pucImageBuffer == NULL)
		{
			pucImageBuffer = (unsigned char *)malloc(iWidth * iHeight * 4);
			cfg_dcmt_enter_png = true;//有内存需要释放
		}
		else
		{
			free(pucImageBuffer);
			pucImageBuffer = NULL;
			pucImageBuffer = (unsigned char *)malloc(iWidth * iHeight * 4);
			cfg_dcmt_enter_png = true;//有内存需要释放
		}

		if(pucImageBuffer == NULL)
		{
			break;
		}
		bGetImageData = 0;
		switch(iColorType)
		{
			case PNG_COLOR_TYPE_RGB_ALPHA:
				for(iIndexY = 0; iIndexY < iHeight; ++iIndexY)
				{
					for(iIndexX = 0; iIndexX < iWidth * 4; iIndexX += 4)
					{
						*(pucImageBuffer + iIndexY * iWidth * 4 + iIndexX + 2) = row_pointers[iIndexY][iIndexX + 0];//r
						*(pucImageBuffer + iIndexY * iWidth * 4 + iIndexX + 1) = row_pointers[iIndexY][iIndexX + 1];//g
						*(pucImageBuffer + iIndexY * iWidth * 4 + iIndexX + 0) = row_pointers[iIndexY][iIndexX + 2];//b
						*(pucImageBuffer + iIndexY * iWidth * 4 + iIndexX + 3) = row_pointers[iIndexY][iIndexX + 3];//a
					}
				}
				bGetImageData = 1;
				break;

			case PNG_COLOR_TYPE_RGB:
			{
				int iTempIndex = 0;
				for(iIndexY = 0; iIndexY < iHeight; ++iIndexY)
				{
					for(iIndexX = 0; iIndexX < iWidth * 3;iIndexX +=3)
					{
						iTempIndex = (iIndexX / 3) * 4;
						*(pucImageBuffer + iIndexY * iWidth * 4 + iTempIndex + 2) = row_pointers[iIndexY][iIndexX + 0];
						*(pucImageBuffer + iIndexY * iWidth * 4 + iTempIndex + 1) = row_pointers[iIndexY][iIndexX + 1];
						*(pucImageBuffer + iIndexY * iWidth * 4 + iTempIndex + 0) = row_pointers[iIndexY][iIndexX + 2];
						*(pucImageBuffer + iIndexY * iWidth * 4 + iTempIndex + 3) = 0xff;
					}
				}
				bGetImageData = 1;
			}
				break;
			default:
				break;
		}
		if(bGetImageData == 1)
		{
			cfg_dcmt_open_png(pucImageBuffer,iWidth, iHeight);
			dcmt_createPngName(filename);
		}
	}while(0);

	if(bGetImageData == 0)
	{
		if(style != 1)
		cfg_WarningCommon(config_cp_lan_sys_dcmt_cant_open[str_config.en_lan][APP_CONFIG_NAME]);
	}
	if(fp != NULL)
	{
		fclose(fp);
		fp = NULL;
	}
	if(bGetImageData == 0)
	{
		return 1;
	}
	else
	{
		return 0;
	}
}

static cfg_dcmt_list *list_now_ptr = NULL;
extern cfg_dcmt_list * cfg_dcmtMenuGet(void);
extern cfg_dcmt_list * cfg_dcmt_MenuAdd(void);
extern cfg_dcmt_list * cfg_dcmt_MenuSub(void);
static uint16_t temp_num = 0;
static int dcmtPngReadAdd(void * param)
{
	bool is_needOpen = false;

	do{
		list_now_ptr = cfg_dcmtMenuGet();
		if(list_now_ptr->ishead_isEnd == 2 && temp_num == 0)return 0;

		list_now_ptr = cfg_dcmt_MenuAdd();
		temp_num++;
//		printf_str("1. temp_num = %d\n",temp_num);

		if(strcmp(list_now_ptr->file_name + strlen(list_now_ptr->file_name) - 3, "png") == 0)
		{
			if(cfg_dcmt_read_png(list_now_ptr->file_path,list_now_ptr->file_name,1) == 1)
			{
				continue;
			}
			else
			{
				temp_num = 0;
				is_needOpen = true;
				return 0;
			}
		}
	}while(list_now_ptr->ishead_isEnd != 2);

	if(list_now_ptr->ishead_isEnd == 2 && temp_num != 0 && is_needOpen == false)
	{
		for(uint16_t i = 0;i < temp_num;i++)
		{
			cfg_dcmt_MenuSub();
//			printf_str("2. temp_num = %d\n",i);
		}
	}

	temp_num = 0;
	return 0;
}
static int dcmtPngReadSub(void * param)
{
	bool is_needOpen = false;

	do{
		list_now_ptr = cfg_dcmtMenuGet();
		if(list_now_ptr->ishead_isEnd == 1 && temp_num == 0)return 0;

		list_now_ptr = cfg_dcmt_MenuSub();
		temp_num++;
//		printf_str("1. temp_num = %d\n",temp_num);

		if(strcmp(list_now_ptr->file_name + strlen(list_now_ptr->file_name) - 3, "png") == 0)
		{
			if(cfg_dcmt_read_png(list_now_ptr->file_path,list_now_ptr->file_name,1) == 1)
			{
				continue;
			}
			else
			{
				temp_num = 0;
				is_needOpen = true;
				return 0;
			}
		}
	}while(list_now_ptr->ishead_isEnd != 1);

	if(list_now_ptr->ishead_isEnd == 1 && temp_num != 0 && is_needOpen == false)
	{
		for(uint16_t i = 0;i < temp_num;i++)
		{
			cfg_dcmt_MenuAdd();
//			printf_str("2. temp_num = %d\n",i);
		}
	}

	temp_num = 0;
	return 0;
}
