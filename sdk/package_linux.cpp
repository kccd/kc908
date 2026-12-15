#include <QDebug>
#include <QRegularExpression>
#include <stdexcept>
#include <cstring>
#include <cstdlib>
#include <QDateTime>
#include "package_linux.h"

#define FILE_DEBUG 1
#define LOG_BUF_SIZE (1024)
#define LOG_LANGUAGE_SIZE (LOG_BUF_SIZE / 2)

Package_linux::Package_linux(QObject *parent) : QObject(parent)
{
    std::memset(&header, 0, sizeof(header));

    header.magic = FILE_MAGIC;
    header.change_log.offset = sizeof(header);
#if FILE_DEBUG
    qDebug() << "Header size = " << sizeof(header);
#endif
    dwPolynomial = 0X4C11DB7;

    output_file = new QFile(OUTPUT_FILE_908_NAME);
    if(output_file->exists())
    {
        output_file->remove();
    }
    if(output_file->open(QIODevice::ReadWrite) != true)
    {
        qDebug() << "can't create output file:"<<output_file->errorString();
    }

#if _WIN64 || _WIN32
    log_file_path = "./";
#else
    log_file_path = "./";
#endif
    log_buffer.resize(LOG_BUF_SIZE);
    log_buffer.fill('\0');
}
uint32_t Package_linux::crc_cal(uint32_t *ptr, uint32_t len, QProgressBar *bar)
{
    uint32_t    xbit;
    uint32_t    data;
    uint32_t    CRC = 0xFFFFFFFF;    // init
    int bits=0;
    while (len--)
    {
        xbit = 1 << 31;
        data = *ptr++;
        //INFO("crc__ = %0x\n", data);
        for (bits = 0; bits < 32; bits++)
        {
            if (CRC & 0x80000000)
            {
                CRC <<= 1;
                CRC ^= dwPolynomial;
            }
            else
            {
                CRC <<= 1;
            }
            if (data & xbit)
            {
                CRC ^= dwPolynomial;
            }
            xbit >>= 1;
        }

        if(len / 5 == 0)
        {
            if (bar) {
                bar->setValue(bar->maximum() - len / 5);
            }
        }
    }
    return CRC;
}
uint16_t Package_linux::checksum_gen(uint16_t *buf, uint32_t size)
{
    uint64_t sum = 0;
    while(size > 1)
    {
        sum += *buf;
        buf++;

        size -= 2;
    }

    if(size > 0)
    {
        uint8_t left_over[2] = {0};
        left_over[0] = *buf;
        sum += *((uint16_t *)left_over);
    }

    while(sum >> 16)
    {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    return ~sum;
}
QString Package_linux::normalize_version(const QString &value)
{
    // Both the upgrade dialog and About screen add their own V prefix.
    const QString v = value.startsWith('v', Qt::CaseInsensitive) ? value.mid(1) : value;
    static const QRegularExpression format(
        QStringLiteral("\\A[0-9][A-Za-z0-9]*(?:[._+-][A-Za-z0-9]+)*\\z"));
    if (v.size() > VERSION_SIZE || !format.match(v).hasMatch())
        throw std::runtime_error("Invalid version: use 1-23 ASCII characters, e.g. 1.2.3 or 1.2.3-rc1");
    return v;
}

void Package_linux::pack_version(const QString &version)
{
    const QByteArray text = normalize_version(version).toLatin1();
    std::memset(header.version, 0, sizeof(header.version));
    std::memcpy(header.version, text.constData(), text.size());
#if FILE_DEBUG
    qDebug() << "version = " << text;
#endif
}
void  Package_linux::pack_log(QString &log, QString &logEn)
{
    if(log.isEmpty() == true)
    {
        header.change_log.size = 0;
        header.system.offset = header.change_log.size + header.change_log.offset;
        return;
    }
    int logEnSize = logEn.toUtf8().size() < LOG_LANGUAGE_SIZE ?
                logEn.toUtf8().size() : LOG_LANGUAGE_SIZE;
    int logChSize = log.toUtf8().size() < LOG_LANGUAGE_SIZE ?
                log.toUtf8().size() : LOG_LANGUAGE_SIZE;
    for(int i = 0; i < logEnSize; ++i)
    {
        log_buffer[i] = logEn.toStdString().c_str()[i];
    }
    for(int i = 0; i < logChSize; ++i)
    {
        log_buffer[LOG_LANGUAGE_SIZE + i] = log.toStdString().c_str()[i];
    }

    uint32_t size = LOG_BUF_SIZE;
#if FILE_DEBUG
    qDebug() << "log size = " << size;
#endif
    header.change_log.size = size;
    header.system.offset = size + header.change_log.offset;


}
void  Package_linux::pack_system(QString &system)
{
    if(system.isEmpty() == true)
    {
        header.system.size = 0;
        header.fpga.offset = header.system.offset;
        return;
    }
    QFile file(system);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open system file!"<< file.errorString()
                 << "path" << system;
        return;
    }
    uint32_t size = file.size();

    system_buffer = file.readAll();

    uint16_t cksum = checksum_gen(reinterpret_cast<uint16_t*>(system_buffer.data()),
                                  size);
#if FILE_DEBUG
    qDebug() << "system size = " << file.size() << ",check sum = " << cksum;
#endif
    system_buffer.append(reinterpret_cast<char*>(&cksum), sizeof(cksum));

    header.system.size = system_buffer.size();
    header.fpga.offset = header.system.size + header.system.offset;

    file.close();
}
void Package_linux::pack_fpga(QString &fpga)
{
    if(fpga.isEmpty() == true)
    {
        header.fpga.size = 0;
        header.rootfs.offset = header.fpga.offset;
        return;
    }
    QFile file(fpga);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open fpga file!"<< file.errorString()
                 <<"path" << fpga;
        return;
    }
    uint32_t size = file.size();

    fpga_buffer = file.readAll();

    uint16_t cksum = checksum_gen(reinterpret_cast<uint16_t*>(fpga_buffer.data()),
                                  size);
#if FILE_DEBUG
    qDebug() << "fpga size = " << file.size() << ",check sum = " << cksum;
#endif
    fpga_buffer.append(reinterpret_cast<char*>(&cksum), sizeof(cksum));

    header.fpga.size = fpga_buffer.size();
    header.rootfs.offset = header.fpga.size + header.fpga.offset;

    file.close();
}
void  Package_linux::pack_rootfs(QString &rootfs)
{
    if(rootfs.isEmpty() == true)
    {
        header.rootfs.size = 0;
        header.pmic.offset = header.rootfs.offset;
        return;
    }
    QFile file(rootfs);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open rootfs file!"<< file.errorString()
                 <<"path" << rootfs;
        return;
    }
    uint32_t size = file.size();

    rootfs_buffer = file.readAll();
    uint16_t cksum = checksum_gen(reinterpret_cast<uint16_t*>(rootfs_buffer.data()),
                                  size);
#if FILE_DEBUG
    qDebug() << "rootfs size = " << file.size() << ",check sum = " << cksum;
#endif
    rootfs_buffer.append(reinterpret_cast<char*>(&cksum), sizeof(cksum));

    header.rootfs.size = rootfs_buffer.size();
    header.pmic.offset = header.rootfs.size + header.rootfs.offset;

    file.close();
}
void  Package_linux::pack_pmic(QString &pmic)
{
    if(pmic.isEmpty() == true)
    {
        header.pmic.size = 0;
        header.rfic.offset = header.pmic.offset;
        return;
    }
    QFile file(pmic);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open pmic file!"<< file.errorString()
                 << "path" << pmic;
        return;
    }
    uint32_t size = file.size();

    pmic_buffer = file.readAll();

    uint32_t cksum = crc_cal(reinterpret_cast<uint32_t*>(pmic_buffer.data()),
                             size / 4,
                             nullptr);
#if FILE_DEBUG
    qDebug() << "pmic size = " << file.size() << ",check sum = " << cksum;
#endif
    pmic_buffer.append(reinterpret_cast<char*>(&cksum), sizeof(cksum));

    header.pmic.size = pmic_buffer.size();
    header.rfic.offset = header.pmic.size + header.pmic.offset;

    file.close();
}
void  Package_linux::pack_rfic(QString &rfic)
{
    if(rfic.isEmpty() == true)
    {
       header.rfic.size = 0;
       header.engine.offset = header.rfic.offset;
       return;
    }
    QFile file(rfic);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open rfic file!"<< file.errorString()
                 << "path" << rfic;
        return;
    }
    uint32_t size = file.size();

    rfic_buffer = file.readAll();
    if (size % 4) {
        uint8_t file_extend = 4 - size % 4;
        for (int i = 0; i < file_extend; ++i) {
            rfic_buffer.append(0xff);
        }
    }
    uint32_t cksum = crc_cal(reinterpret_cast<uint32_t*>(rfic_buffer.data()),
                             rfic_buffer.size() / 4,
                             nullptr);
#if FILE_DEBUG
    qDebug() << "rfic size = " << file.size() << ",check sum = " << cksum;
#endif
    rfic_buffer.append(reinterpret_cast<char*>(&cksum), sizeof(cksum));

    header.rfic.size = rfic_buffer.size();
    header.engine.offset = header.rfic.size + header.rfic.offset;


    file.close();
}
void Package_linux::pack_engine(QString &engine)
{
    if(engine.isEmpty() == true)
    {
       header.engine.size = 0;
       header.ui.offset = header.engine.offset;
       return;
    }
    QFile file(engine);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open engine file!"<< file.errorString()
                 << "path" << engine;
        return;
    }
    uint32_t size = file.size();
#if FILE_DEBUG
    qDebug() << "engine size = " << file.size();
#endif
    header.engine.size = size;
    header.ui.offset = size + header.engine.offset;

    engine_buffer = file.readAll();

    file.close();
}
void Package_linux::pack_ui(QString &ui)
{
    if(ui.isEmpty() == true)
    {
       header.ui.size = 0;
       return;
    }
    QFile file(ui);
    if(file.open(QIODevice::ReadOnly) != true)
    {
        qDebug() <<"Can't open UI file!"<< file.errorString()
                 << "path" << ui;
        return;
    }
    uint32_t size = file.size();
#if FILE_DEBUG
    qDebug() << "UI size = " << file.size();
#endif
    header.ui.size = size;

    ui_buffer = file.readAll();

    file.close();
}
void  Package_linux::log_save(void)
{
    QFile file(log_file_path + "kc908_log");

    if(file.open(QIODevice::ReadWrite) != true)
    {
        qDebug() <<"Can't open log file!"<< file.errorString();
        return;
    }
    QByteArray content = file.readAll();
    QString div_line = "\n-------------\n";
    QDate date = QDate::currentDate();
    QTime time = QTime::currentTime();
    QString date_string = date.toString(Qt::ISODate);
    QString time_string = time.toString(Qt::ISODate);

    div_line += date_string + " "  + time_string;
    div_line += "\nversion: ";
    div_line += header.version;
    div_line += "\nlog:\n" + log_buffer + "\n";

//    qDebug() << "div_line is" << div_line;
    content += div_line;

    file.seek(SEEK_SET);
    file.write(content);

    file.close();
}
void  Package_linux::pack_handle(QProgressBar *bar)
{
#if FILE_DEBUG
    qDebug() <<"****************************************";
    qDebug() << "log offset = " << header.change_log.offset;
    qDebug() << "log size = " << header.change_log.size;
    qDebug() << "log buffer size = " << log_buffer.size();
    qDebug() << " ";

    qDebug() << "system offset = " << header.system.offset;
    qDebug() << "system size = " << header.system.size;
    qDebug() << "system buffer size = " << system_buffer.size();
    qDebug() << " ";

    qDebug() << "fpga offset = " << header.fpga.offset;
    qDebug() << "fpga size = " << header.fpga.size;
    qDebug() << "fpga buffer size = " << fpga_buffer.size();
    qDebug() << " ";

    qDebug() << "rootfs offset = " << header.rootfs.offset;
    qDebug() << "rootfs size = " << header.rootfs.size;
    qDebug() << "rootfs buffer size = " << rootfs_buffer.size();
    qDebug() << " ";

    qDebug() << "pmic offset = " << header.pmic.offset;
    qDebug() << "pmic size = " << header.pmic.size;
    qDebug() << "pmic buffer size = " << pmic_buffer.size();
    qDebug() << " ";

    qDebug() << "rfic offset = " << header.rfic.offset;
    qDebug() << "rfic size = " << header.rfic.size;
    qDebug() << "rfic buffer size = " << rfic_buffer.size();

    qDebug() << "engine offset = " << header.engine.offset;
    qDebug() << "engine size = " << header.engine.size;
    qDebug() << "engine buffer size = " << engine_buffer.size();

    qDebug() << "ui offset = " << header.ui.offset;
    qDebug() << "ui size = " << header.ui.size;
    qDebug() << "ui buffer size = " << ui_buffer.size();
    qDebug() <<"****************************************";
#endif
    QByteArray content = log_buffer + system_buffer + fpga_buffer + rootfs_buffer +
            pmic_buffer + rfic_buffer + engine_buffer + ui_buffer;
#if FILE_DEBUG
    qDebug() << "content size=" << content.size();
#endif
    uint8_t remain;
    if((remain = content.size() % 4) != 0)
    {
        remain = 4 - remain;
        QByteArray remain_data;
        remain_data.resize(remain);
        for(uint8_t i = 0; i < remain; i++)
        {
            remain_data[i] = 0xff;
        }
        content += remain_data;
        header.ui.size += remain;
        header.remain = remain;
#if FILE_DEBUG
    qDebug() << "remain =" << remain;
    qDebug() << "resize =" << content.size();
#endif
    }
    //tea encode
    encoder.encode(content.data() + header.change_log.size, content.size() - header.change_log.size);

    bar->setMaximum(content.size() / (4 * 5));
//    header.crc = this->crc_cal((uint32_t *)content.data(), content.size() / 4, bar);
    header.checksum = this->checksum_gen((uint16_t *)content.data(), content.size() / 2);
#if FILE_DEBUG
    QString valueHex = QString("%1").arg(header.checksum, 0, 16);
    qDebug() << "checksum=" << valueHex;
#endif
    output_file->write((const char *)&header, sizeof(header));
    output_file->write(content);

    QString copy_file_name = log_file_path + "sdr_908.kc" + "-" + header.version;
    output_file->copy(copy_file_name);
#if FILE_DEBUG
    qDebug() << "output file size =" << output_file->size();
#endif
    output_file->close();
    log_save();

    clearPar();
}
void Package_linux::clearPar(void)
{
    memset(&header, 0, sizeof(header));
    log_buffer.clear();
    system_buffer.clear();
    fpga_buffer.clear();
    rootfs_buffer.clear();
    pmic_buffer.clear();
    rfic_buffer.clear();
    engine_buffer.clear();
    ui_buffer.clear();
}
