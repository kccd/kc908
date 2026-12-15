
#include <math.h>
#include <stdlib.h>
#define N 4096
/*定义复数类型*/
typedef struct{
double real;
double img;
}complex;


complex *x, W[N]; /*输入序列,变换核*/
int size_x=4096;      /*输入序列的大小，在本程序中仅限2的次幂*/
double PI = 3.141592654;         /*圆周率*/
void fft();     /*快速傅里叶变换*/
void initW();   /*初始化变换核*/
void change(); /*变址*/
void add(complex ,complex ,complex *); /*复数加法*/
void mul(complex ,complex ,complex *); /*复数乘法*/
void sub(complex ,complex ,complex *); /*复数减法*/
float *  output();/*输出快速傅里叶变换的结果*/



float *FFTmain(int len ,complex * data)
{
    size_x = len;
    x = data;
    initW();//调用变换核
    fft();//调用快速傅里叶变换
    return output();
}

/*快速傅里叶变换*/
void fft()
{
    int i=0,j=0,k=0,l=0;
    complex up,down,product;
    change();  //调用变址函数
    for(i=0;i< log(size_x)/log(2) ;i++)        /*一级蝶形运算 stage */
    {
        l=1<<i;
        for(j=0;j<size_x;j+= 2*l )     /*一组蝶形运算 group,每个group的蝶形因子乘数不同*/
        {
            for(k=0;k<l;k++)        /*一个蝶形运算 每个group内的蝶形运算*/
            {
                mul(x[j+k+l],W[size_x*k/2/l],&product);
                add(x[j+k],product,&up);
                sub(x[j+k],product,&down);
                x[j+k]=up;
                x[j+k+l]=down;
            }
        }
    }
}



/*初始化变换核，定义一个变换核，相当于旋转因子WAP*/
void initW()
{
    int i;
//    W=(complex *)malloc(sizeof(complex) * size_x);  //生成变换核
    for(i=0;i<size_x;i++)
    {
        W[i].real=cos(2*PI/size_x*i);   //用欧拉公式计算旋转因子
        W[i].img=-1*sin(2*PI/size_x*i);
    }
}



/*变址计算，将x(n)码位倒置*/
void change()
{
  complex temp;
  unsigned short i=0,j=0,k=0;
  double t;
  for(i=0;i<size_x;i++)
  {
    k=i;j=0;
    t=(log(size_x)/log(2));
  while( (t--)>0 )    //利用按位与以及循环实现码位颠倒
  {
    j=j<<1;
    j|=(k & 1);
    k=k>>1;
  }
  if(j>i)    //将x(n)的码位互换
  {
    temp=x[i];
    x[i]=x[j];
    x[j]=temp;
  }
  }
  output();
}



/*输出傅里叶变换的结果*/
float* output()
{
	int i = 0;
	static float outdata[N];
	for(i=0;i<size_x;i++)
	{
		outdata[i] = 20 * log10(sqrt(x[i].real*x[i].real + x[i].img*x[i].img));
	}
	return outdata;
}


void add(complex a,complex b,complex *c)  //复数加法的定义
{
    c->real=a.real+b.real;
    c->img=a.img+b.img;
}


void mul(complex a,complex b,complex *c)  //复数乘法的定义
{
    c->real=a.real*b.real - a.img*b.img;
    c->img=a.real*b.img + a.img*b.real;
}


void sub(complex a,complex b,complex *c)  //复数减法的定义
{
    c->real=a.real-b.real;
    c->img=a.img-b.img;
}

double noise = 0.5;
double amp = 1.0;
double fstep =5;
float * selftest()
{
    static float phase = 0.0f;
    static float freq = 0.2f;
    static int dir = 1;
//    float datI[N], datQ[N];
    static complex Cdata[N];
	for(int i = 0; i < N; i++)
	{
		float nphase = noise * ((float)rand() / RAND_MAX - 0.5f);
//		float nphase = 0;
		//numerical oscillator
		float si = amp * cos(phase + nphase);
		float sq = amp * sin(phase + nphase);
//		printf_str("phase = %f\n",phase);

//		datI[i] = si;
//		datQ[i] = sq;

		//phase accumulator
		phase += freq;
		if(phase > 2 * M_PI) phase -= 2.0f * (float)M_PI;
		else if(phase < -2 * M_PI) phase += 2.0f * (float)M_PI;

		//triangle freq sweep
		freq += fstep * dir;
		if(dir > 0)
		{
			if(freq >=  M_PI)
			{
				freq =  2*M_PI - freq;
				dir = -1;
			}
		}
		else
		{
			if(freq <= -M_PI)
			{
				freq = -2*M_PI - freq;
				dir = 1;
			}
		}
		Cdata[i].real = si;
		Cdata[i].img = sq ;
//		printf_str("Cdata[i].real = %f\n",Cdata[i].img);
	}
    return FFTmain(N,Cdata);
}

