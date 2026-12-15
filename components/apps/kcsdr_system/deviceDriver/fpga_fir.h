#ifndef __FPGA_FIR_H__
#define __FPGA_FIR_H__
#define ALPHA_BUF_SIZE  (14425)
//amp 补偿，当修改表格内容后需要再次确认是否需要修改该补偿值
#define RBW_OFFSET (7.585884f)

extern const float lambda_buf[ALPHA_BUF_SIZE];
extern const float alpha_buf[ALPHA_BUF_SIZE];
extern const float amp_buf[ALPHA_BUF_SIZE];

extern const float demo_amp_buf[ALPHA_BUF_SIZE];
extern const float demo_lambda_buf[ALPHA_BUF_SIZE];
#endif