#ifndef PACKAGE_LINUX_H
#define PACKAGE_LINUX_H

#include <QObject>
#include <stdint.h>
#include <QString>
#include <QFileInfo>
#include <QProgressBar>
#include "tea.h"

#define  FILE_MAGIC     (0x4B434c) //"KCL"
#define  VERSION_SIZE   (23)
#if _WIN64 || _WIN32
#define OUTPUT_FILE_908_NAME    ("./sdr_908.kc")
#else
#define OUTPUT_FILE_908_NAME    ("./sdr_908.kc")
#endif


class Package_linux : public QObject
{
    Q_OBJECT

public:
    explicit Package_linux(QObject *parent = 0);
    static QString normalize_version(const QString &value);
    void     pack_version(const QString &version);
    void     pack_log(QString &log,QString &logEn);
    void     pack_system(QString &system);
    void     pack_rootfs(QString &rootfs);
    void     pack_pmic(QString &pmic);
    void     pack_rfic(QString &rfic);
    void     pack_engine(QString &engine);
    void     pack_ui(QString &ui);
    void     pack_handle(QProgressBar *bar);
    void     pack_fpga(QString &fpga);
signals:

public slots:

private:
    struct file_index
    {
        uint32_t offset;
        uint32_t size;
    };
#ifdef __GNUC__
    struct __attribute__((packed))
#elif _MSC_VER
    __pragma(pack(push, 1))
    struct
#endif
    {
        uint32_t                    magic;
        char                        version[VERSION_SIZE + 1];
        struct file_index           change_log;
        struct file_index           system;
        struct file_index           fpga;
        struct file_index           rootfs;
        struct file_index           pmic;
        struct file_index           rfic;
        struct file_index           engine;
        struct file_index           ui;
        uint16_t                    checksum;
        uint8_t                     remain;
     }header;
#if _MSC_VER
    __pragma(pack(pop))
#endif
     QFile *output_file;
     QByteArray                     log_buffer;
     QByteArray                     system_buffer;
     QByteArray                     fpga_buffer;
     QByteArray                     rootfs_buffer;
     QByteArray                     pmic_buffer;
     QByteArray                     rfic_buffer;
     QByteArray                     engine_buffer;
     QByteArray                     ui_buffer;
     Tea                            encoder;

     uint32_t                       dwPolynomial;
     QString                        log_file_path;
     uint32_t crc_cal(uint32_t *ptr, uint32_t len,QProgressBar *bar);
     uint16_t checksum_gen(uint16_t *buf, uint32_t size);
     void     log_save(void);
     void     clearPar(void);
};

#endif // PACKAGE_LINUX_H
