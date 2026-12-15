// #pragma once
#include <stdint.h>
#ifdef __ICCARM__ 
    #define PACKED_STRUCT __packed struct
#endif
#ifdef __GNUC__
    #define PACKED_STRUCT  struct __attribute__ ((packed))
#endif

// #include "3dmath_helper.h"

//---------------------telemetry-----------------------
#define TELEMETRY_MOTION_GYRO_GAIN      100.0   //0.01dps/LSB
#define TELEMETRY_MOTION_ACC_GAIN       1000.0  //0.001g /LSB
#define TELEMETRY_MOTION_MAG_GAIN       100.0   //0.01uT /LSB

//---------------------channels------------------------
#define TELEMETRY_MOTION_GYRO_GAIN      100.0   //0.01dps/LSB
#define TELEMETRY_MOTION_ACC_GAIN       1000.0  //0.001g /LSB
#define TELEMETRY_MOTION_MAG_GAIN       100.0   //0.01uT /LSB
#define TELEMETRY_STATUS                0   	//timestamp,status,power
#define TELEMETRY_MOTION                1   	//timestamp,gyro,acc,magn,imu_temp
#define TELEMETRY_GPS               	2   	//timestamp,lat,lon,alt,sats
#define TELEMETRY_NAVIGATION	        3       //timestamp,att(q),vel,pos
#define TELEMETRY_BARO                  4       //timestamp,pressure,temperature
#define TELEMETRY_ATMOS                 5       //timestamp,total P/T, static P/T, alpha, beta
#define TELEMETRY_QUATERNION            6       //timestamp,quaternion attitude
#define TELEMETRY_EXTADC0               7       //timestamp,adc group 0 ch1-n
#define TELEMETRY_SERIAL0               8       //timestamp,external serial port 0
#define TELEMETRY_EXTADC1               9       //timestamp,adc group 1 ch1-n
#define TELEMETRY_ENGINECTRL            10      //timestamp,engine command
#define TELEMETRY_ENGINEPARAM		11	//timestamp,engine engineering parameters
#define TELEMETRY_ENGINETLM             12      //timestamp,engine sensor measurements
#define TELEMETRY_EPSTLM                13      //timestamp,electrical power system parameters
#define TELEMETRY_EPSCTRL               14      //timestamp,eps control
#define TELEMETRY_XRS290                15      //timestamp,gyrox,gyroy,temp
#define TELEMETRY_TOWERAMP_TLM          16      //timestamp,status,fwd power,rev power,temp,bias,voltage,current,in power, fan speed
#define TELEMETRY_TOWERAMP_CTRL         17      //timestamp,toweramp control command
#define TELEMETRY_SDR_TLM               18      //timestamp,type,status,sdr tlm variables
#define TELEMETRY_SDR_CTRL              19      //timestamp,sdr control command

#define TELEMETRY_FDR                   28      //timestamp,flight data recorder status
#define TELEMETRY_TASKMON               29      //timestamp,task monitor
#define TELEMETRY_MARK                  30      //timestamp,time mark id
#define TELEMETRY_DEBUG                 31      //timestamp,debug message

#define TELEMETRY_IP                   255      //ip packet
#define TELEMETRY_MPEGTS               254      //mpeg ts packet (fixed 188 byte)
#define TELEMETRY_LONGPKT              253      //seq(countdown), long packet fragment

#define TELEMETRY_TS_LEN               188      //mpeg ts packet size
#define TELEMETRY_LONGPKT_FRAG         253      //long packet fragment max length
#define LONGPKT_EOP                    0x8000

/*
  Hyper frame format
  offset        size         defination
  0             2            fragment sequence number, MSB = 1 means END of PACKET
  2             253          long packet fragment, payload bytes
*/

//------------------long packet types------------------
#define LONGPKT_SDR_BINARY                1      //type(LONGPKT_SDR_BINARY), timestamp, sdr_payload_type, sdr_payload_bytes




//------------------------fdr---------------------
#define FDR_IMU_FAST   0
#define FDR_IMU_MED    1
#define FDR_MAG        2
#define FDR_BARO       3
#define FDR_NAV        4
#define FDR_GPS        5
#define FDR_GPS_ECEF   6
#define FDR_STATUS     29
#define FDR_MARK       30
#define FDR_INSERT     31

#define FDR_RUNNING    0
#define FDR_DISKFULL   1
#define FDR_ENABLE     2
#define FDR_KEEP_REC   3

//------------------------barometer---------------
typedef PACKED_STRUCT {
    uint32_t timestamp;
    float pressure;
    float temperature;
} baro_data_t;

//------------------------imud--------------------
// typedef PACKED_STRUCT {
//     uint32_t timestamp;
//     vec3f gyro;//rad/s
//     vec3f body_acc;//g
//     float temp;//`C
//     uint16_t status;//imu status bits
// }imu_data_t;

// typedef PACKED_STRUCT {
//     uint32_t timestamp;
//     vec3f h;
// }mag_data_t;

//------------------------gpsd--------------------
#define GPS_FIX_NO      0
#define GPS_FIX_DR      1       //Dead Reckoning only
#define GPS_FIX_2D      2       //2d fix
#define GPS_FIX_3D      3       //3d fix
#define GPS_FIX_GPSDR   4       //GPS+DR
#define GPS_FIX_TIME    5       //time only fix

//flags
#define GPS_FIXOK       (1<<0)
#define GPS_DIFFSOL     (1<<1)
#define GPS_WKNSET      (1<<2)  //week number valid
#define GPS_TOWSET      (1<<3)  //time of week valid

typedef PACKED_STRUCT {
    uint32_t timestamp;
    //from NAV-SOL
    uint32_t itow;//gps millisecond time of week
    uint32_t ftow;//gps fractional nanoseconds remainder
    //from NAV-POSLLH
    int32_t lon;//longitude: 1e-7,+-180deg
    int32_t lat;//latitude:  1e-7,+-90deg
    int32_t alt;//altitude:  mm
    //from NAV-VELNED
    uint32_t gs;//ground speed: cm/s
    int32_t vs;//vertical speed: cm/s
    int16_t heading;//heading: 1e-2,+-180deg
    //from NAV-SOL
    uint8_t num_sv;//satellites used
} gps_navigation_data_t; //23bytes

//all from NAV-SOL
// typedef PACKED_STRUCT {
//     uint32_t timestamp;
//     uint32_t itow;//gps millisecond time of week
//     int32_t  ftow;//gps fractional nanoseconds remainder
//     vec3l ecef_pos;//position in ecef axes
//     uint32_t pos_accuracy;
//     vec3l ecef_vel;//velocity in ecef axes
//     uint32_t vel_accuracy;
//     uint16_t pDOP;//position DOP
//     uint8_t  num_sv;
//     uint8_t  gpsfix;
//     uint8_t  flags;
// } gps_solution_data_t;

//------------------engine ctrl------------------------------
#define ENGINECTRL_O_PRESSURIZE     0       //氧化剂储箱增压
#define ENGINECTRL_O_VENT           1       //氧化剂储箱泄放
#define ENGINECTRL_F_PRESSURIZE     2       //燃料储箱增压
#define ENGINECTRL_F_VENT           3       //燃料储箱泄放
#define ENGINECTRL_START	    4       //发动机启动
#define ENGINECTRL_STOP             5       //发动机关机
#define ENGINECTRL_MANUAL_PURGE     6       //手动吹除
#define ENGINECTRL_CLOSED_LOOP      7       //闭环推力/混合比控制

typedef PACKED_STRUCT {
    uint32_t timestamp;

    //bitfield
    uint16_t ops;

    //closed loop mode, thurst and mix ratio setpoints
    uint16_t thurst;//thurst level, 0 for 0%, 10000 for 100%
    uint16_t mixratio;//O/F mass flow, 0 for 0.000, 10000 for 10.000

    //open loop mode, valve setpoints
    uint16_t o_valve;//Oxidizer valve opening, 0 for 0%, 10000 for 100%
    uint16_t f_valve;//Fuel valve opening, 0 for 0%, 10000 for 100%

    //gimbal position
    int16_t x_pos;//0 for 0.00deg, -30000 for -30.000deg, +30000 for +30.000deg
    int16_t y_pos;

    //exhaust nozzle direction (roll control)
    int16_t z_pos;//0 for 0.00deg, -30000 for -30.000deg, +30000 for +30.000deg
} engine_ctrl_data_t;

//------------------xrs290evm--------------------------------
typedef PACKED_STRUCT {
    uint32_t timestamp;
    float x;
    float y;
    float temp;
} xrs290_msg_t;

//------------------Tower Amplifier--------------------------

//status bits 
#define TOWERAMP_HPAON          0  //high power amplifier on
#define TOWERAMP_FAULT          1  //amplifier fault
#define TOWERAMP_COMPENSATE     2  //auto bias: temperature and voltage compensation
#define TOWERAMP_ALC            3  //auto bias: forward power auto level control
#define TOWERAMP_UNCAL          4  //fault: amplifier not calibrated
#define TOWERAMP_TEMPHIGH       5  //warning / fault: temperature high
#define TOWERAMP_REVHIGH        6  //warning / fault: reverse power high
#define TOWERAMP_CURRENTHIGH    7  //warning / fault: current high
#define TOWERAMP_VOLTAGEERR     8  //fault: voltage out of range
#define TOWERAMP_INPUTHIGH      9  //warning / fault: input power too high
#define TOWERAMP_FANSTOP        10  //warning: fan stopped

typedef PACKED_STRUCT {
    uint32_t timestamp;
    uint8_t level;//Power level, 0-3, 0 for off
    uint8_t _rsvd;
    uint16_t status;
    float fwd; //Forward power, Watt
    float rev; //Reverse power, Watt
    float temp;//Amp Case Temp, `C
    float bias;//Bias, Volts
    float voltage;//DC Voltage, Volts
    float current;//DC Current, Amps
    float inpower;//RF input power, dBm
    float fanspeed;//fan speed, rpm
} toweramp_msg_t;

#define TOWERAMP_LEVELS    4
#define TOWERAMP_BIAS_MAX  1023         //for pwm mode

//function switches
#define TOWERAMP_ALCEN    0   //use fwd power ALC. 
                              //if not, use temperature and voltage compensation
typedef PACKED_STRUCT {
    uint32_t magic;
    uint8_t level;   //default Power level, 0-(TOWERAMP_LEVELS-1), 0 for off
    uint8_t func;          //function switches
    uint8_t _rsvd[2];

    float freq_range[2];   //frequency low limit, high limit, MHz
    float level_power[TOWERAMP_LEVELS];  //bias power for each level
    float temp_limit[2];   //temp warning, fault
    float rev_limit[2];    //reverse power warning, fault
    float voltage_limit[2];//voltage low limit, high limit, V
    float current_limit[2];//current warning, fault
    float inpower_limit[2];//input power warning, fault
    
    float nominal_bias[TOWERAMP_LEVELS]; //bias point for each level, 0-4095
    float bias_tempco[TOWERAMP_LEVELS];  //bias temperature coefficient, LSB/`C
    float bias_voltco[TOWERAMP_LEVELS];  //bias voltage coefficient, LSB/V
    
    float fwd_scale;
    float rev_scale;
    float voltage_scale;
    float current_scale;
    float inpower_offset;
    float inpower_scale;
} toweramp_cfg_t;

typedef PACKED_STRUCT {
    uint32_t timestamp;
    uint8_t cmd;
    /*
        0 = set level,
        1 = go to auto bias mode,
        2 = set bias,
        3 = write config
        4 = read config
    */
    uint8_t level;
    uint16_t bias;
    toweramp_cfg_t cfg;
} toweramp_ctrl_t;

//------------------SDR--------------------------------------
#define SDR_TYPE_UNITTC         0
#define SDR_TYPE_SBAND_ISL      1
#define SDR_TYPE_LPSDR          2

//status bits
#define SDR_STANDBY             0  //standby or wait
#define SDR_RX                  1  //rx enable
#define SDR_TX                  2  //tx enable
#define SDR_TX_BURST            3  //tx burst enable
#define SDR_FAULT               4  //fault occurred, back to wait state
#define SDR_RF_TWOPORT          5  //two RF port (TX + RX) or one RF port (TRX halfduplex)
#define SDR_RS485_EN            6
#define SDR_CHARGING            7
#define SDR_CHARGING_OK         8
#define SDR_NOBAT               9
#define SDR_COMPENSATE          10 //auto bias: temperature and voltage compensation
#define SDR_ALC                 11 //auto bias: forward power auto level control
#define SDR_UNCAL               12 //fault: amplifier not calibrated
#define SDR_HPA_TEMPHIGH        13 //warning / fault: HPA temperature high
#define SDR_REVHIGH             14 //warning / fault: reverse power high
#define SDR_CURRENTHIGH         15 //warning / fault: current high
#define SDR_VOLTAGEERR          16 //fault: voltage out of range
#define SDR_BAT_TEMPHIGH        17 //warning / fault: BAT temperature high
#define SDR_BAT_TEMPLOW         18 //warning / fault: BAT temperature high
#define SDR_CHG_VOLTAGEHIGH     19 //fault: charging voltage high
#define SDR_BAT_CAPLOW			20 //fault: battery level (remaining capacity) low

typedef PACKED_STRUCT {
    uint32_t timestamp;
    //ch1,2,3
    uint8_t type;        //SDR_TYPE_LPSDR
    uint8_t app[11];     //Running application name
    //ch4
    uint32_t status;     //Status bits
    //ch5
    uint16_t tx_pkts;   //Packets in send buffer
    uint16_t rx_pkts;   //Packets in recv buffer
    //ch6
    uint32_t tx_count;  //Total packets sent
    //ch7
    uint32_t rx_count;  //Total packets recved
    //ch8
    uint32_t tx_freq;   //TX center freq, Hz
    //ch9
    uint32_t rx_freq;   //RX center freq, Hz
    //ch10
    uint32_t tx_fs;     //TX sample rate, Hz
    //ch11
    uint32_t rx_fs;     //RX sample rate, Hz
    //ch12
    float tx_pwr;       //TX Power setting, Watt
    //ch13
    float rx_gain;      //RX Channel Gain, dB   
    //ch14,15
    float tx_fwd;       //Forward power, Watt
    float tx_rev;       //Reverse power, Watt
    //ch16,17,18
    float rx_rssi;      //RX Power sensor, dBm
    float rx_i_off;     //RX I Channel DC Offset, Volts
    float rx_q_off;     //RX Q Channel DC Offset, Volts
    //ch18~29
    float cpu_temp;     //CPU Temp, `C
    float hpa_temp;     //HPA Temp, `C
    float hpa_bias;     //HPA Bias, Volts
    float bat_v;        //Battery Voltage, Volts
    float bat_i;        //Battery Current, Amps
    float bat_cap;      //Battery capacity remaining, Ah
    float bat_cell_v[3];//Battery cell voltages
    float chg_v;        //Charge Voltage, Volts
    float chg_i;        //Charge Current, Amps
    float disk_usage;   //Disk usage percent, 0~100
} lpsdr_msg_t;

//sdr long packet type definations
#define SDR_BINARY_FFT          0       //spectrum data, int16_t, dBm
#define SDR_BINARY_FFT_2CH      1       //spectrum data, int16_t, dBm
#define SDR_BINARY_IQ           2       //raw iq samples, int16_t[2]
#define SDR_BINARY_IQ_2CH       3       //raw iq samples * 2ch, int16_t[2][2]
#define SDR_BINARY_BB           4       //baseband waveform, int16_t
#define SDR_BINARY_BB_CMPLX     5       //baseband waveform, int16_t[2]
#define SDR_BINARY_DATA         6       //telemetry data struct, uint8_t, bytes
#define SDR_BINARY_ADC          7       //adc raw samples, int16_t

/*
 * SDR Binary data format
 * Offset    Size    Defination
 * 0         4       timestamp (micros)
 * 4         1       binary type (SDR_BINARY_*)
 * 5         n       binary data
*/

//------------------status bits------------------------------
#define STATUS_IMU_OVERFLOW     0      //imu sensor overflow
#define STATUS_IMU_TEMPLOW      1
#define STATUS_IMU_TEMPHIGH     2
#define STATUS_IMU_STSERR       3      //imu selftest error
#define STATUS_MAG_OVERFLOW     4

#define STATUS_GPS_LOCK         8
#define STATUS_GPS_DIFF         9      //differential or enhanced gps

#define STATUS_FDR_RUNNING      16
#define STATUS_FDR_ERASING      17      //use with spiflash
#define STATUS_FDR_DISKFULL     18
#define STATUS_FDR_DISKERR      19
#define STATUS_FDR_OVERRUN      20

#define STATUS_BARO_PRESLOW     21
#define STATUS_BARO_PRESHIGH    22
#define STATUS_BARO_TEMPLOW     23
#define STATUS_BARO_TEMPHIGH    24

#define STATUS_VCC_LOW          25
#define STATUS_VCC_HIGH         26

#define STATUS_CANBUS_ONLINE    27

#define STATUS_PARACHUTE        30
#define STATUS_RUN              31

#define STATUS_IMU_TEMP_GAIN    100.0

#define FAIL_SYSTEM             32
#define FAIL_ACC                33
#define FAIL_GYRO               34
#define FAIL_MAG                35
#define FAIL_PRESSURE           36
#define FAIL_GNSS               37
#define FAIL_MEMORY             38

#define FILTER_GRAVITY          48
#define FILTER_COMPASS          49
#define FILTER_BARO_ALT         50
#define FILTER_GNSS             51
#define FILTER_ZUPT             52
#define FILTER_EXT              53

#define SYSTEM_STATUS_BITS      32
#define SYSTEM_STATUS_BYTES     4

