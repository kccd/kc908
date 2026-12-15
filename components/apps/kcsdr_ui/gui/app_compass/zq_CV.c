#include "zq_CV.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


ZqImage* imrotate(ZqImage* bmpImg,int Angle,ZqImage* bmpImgRot)
{
	 //图片旋转处理
//	ZqImage* bmpImgRot;
    double angle;//要旋转的弧度数
    int width = 0;
    int height = 0;
    int step = 0;
	int Rot_step = 0;
	int channels = 4;
    int i, j, k;
	width = bmpImg->width;
	height = bmpImg->height;
	channels = bmpImg->channels;
    int midX_pre,midY_pre,midX_aft,midY_aft;//旋转前后的中心点的坐标
    midX_pre = width / 2;
    midY_pre = height / 2;
    int pre_i,pre_j,after_i,after_j;//旋转前后对应的像素点坐标
    angle = 1.0 * Angle * PI / 180;
	//初始化旋转后图片的信息
//	bmpImgRot = (ZqImage*)malloc(sizeof(ZqImage));
	bmpImgRot->channels = channels;
	bmpImgRot->width = bmpImg->width;
	bmpImgRot->height = bmpImg->height;
	midX_aft =bmpImgRot->width / 2;
    midY_aft = bmpImgRot->height / 2;
	step = channels * width;
	Rot_step = channels * bmpImgRot->width;
	//初始化旋转图像
	for(i=0; i<bmpImgRot->height; i++)
	{
		for(j=0; j<bmpImgRot->width; j++)
		{
			for(k=0; k<channels; k++)
			{
				bmpImgRot->imageData[(bmpImgRot->height-1-i)*Rot_step+j*channels+k] = 0;
			}
		}
	}
	//坐标变换
	for(i = 0;i < bmpImgRot->height;i++)
	{
		for(j = 0;j < bmpImgRot->width;j++)
		{
			after_i = i - midX_aft;
			after_j = j - midY_aft;
			pre_i = (int)(cos((double)angle) * after_i - sin((double)angle) * after_j) + midX_pre;
			pre_j = (int)(sin((double)angle) * after_i + cos((double)angle) * after_j) + midY_pre;

			if(pre_i >= 0 && pre_i < height && pre_j >= 0 && pre_j < width)//在原图范围内
				for(k=0; k<channels; k++)
				{
					bmpImgRot->imageData[i * Rot_step + j*channels +k] = bmpImg->imageData[pre_i * step + pre_j*channels + k];
				}
		}
	}
	return bmpImgRot;
}

ZqImage* imscale(ZqImage* bmpImg,double dy,double dx)
{
	 //图片缩放处理
	ZqImage* bmpImgSca;
    int width = 0;
    int height = 0;
	int channels = 1;
    int step = 0;
	int Sca_step = 0;
    int i, j, k;
	width = bmpImg->width;
	height = bmpImg->height;
	channels = bmpImg->channels;
    int pre_i,pre_j,after_i,after_j;//缩放前对应的像素点坐标
	//初始化缩放后图片的信息
	bmpImgSca = (ZqImage*)malloc(sizeof(ZqImage));
	bmpImgSca->channels = channels;
	bmpImgSca->width = (int)(bmpImg->width*dy + 0.5);
	bmpImgSca->height = (int)(bmpImg->height*dx + 0.5);
	step = channels * width;
	Sca_step = channels * bmpImgSca->width;
	bmpImgSca->imageData = (unsigned char*)malloc(sizeof(unsigned char)*bmpImgSca->width*bmpImgSca->height*channels);

    if (channels == 1)
    {
		//初始化缩放图像
		for (i=0; i<bmpImgSca->height; i++)
		{
			for (j=0; j<bmpImgSca->width; j++)
			{
				bmpImgSca->imageData[(bmpImgSca->height-1-i)*Sca_step+j] = 0;
			}
		}
		//坐标变换
		for(i = 0;i < bmpImgSca->height;i++)
		{
			for(j = 0;j < bmpImgSca->width;j++)
			{
				after_i = i;
				after_j = j;
				pre_i = (int)(after_i / dx + 0);
				pre_j = (int)(after_j / dy + 0);
				if(pre_i >= 0 && pre_i < height && pre_j >= 0 && pre_j < width)//在原图范围内
				{
					bmpImgSca->imageData[i * Sca_step + j] = bmpImg->imageData[pre_i * step + pre_j];
				}
			}
		}
    }
    else if (channels == 3)
    {
		//初始化缩放图像
		for(i=0; i<bmpImgSca->height; i++)
		{
			for(j=0; j<bmpImgSca->width; j++)
			{
				for(k=0; k<3; k++)
                {
					bmpImgSca->imageData[(bmpImgSca->height-1-i)*Sca_step+j*3+k] = 0;
                }
			}
		}
		//坐标变换
		for(i = 0;i < bmpImgSca->height;i++)
		{
			for(j = 0;j < bmpImgSca->width;j++)
			{
				after_i = i;
				after_j = j;
				pre_i = (int)(after_i / dx + 0.5);
				pre_j = (int)(after_j / dy + 0.5);
				if(pre_i >= 0 && pre_i < height && pre_j >= 0 && pre_j < width)//在原图范围内
					for(k=0; k<3; k++)
					{
						bmpImgSca->imageData[i * Sca_step + j*3 +k] = bmpImg->imageData[pre_i * step + pre_j*3 + k];
					}
			}
		}
    }
	return bmpImgSca;
}
