#include <QApplication>
#include <QFile>
#include <QFileInfo>
#include <QStringList>
#include <QProgressBar>
#include <cstdio>
#include <stdexcept>
#include "package_linux.h"

int main(int argc, char **argv) try
{
    QApplication app(argc, argv);
    const bool full = argc == 3 && (QString::fromLocal8Bit(argv[1]) == "--v15" ||
                                    QString::fromLocal8Bit(argv[1]) == "--v14" ||
                                    QString::fromLocal8Bit(argv[1]) == "--v12");
    if (!full && argc != 2) {
        std::fprintf(stderr, "Usage: pack_user_test [--v15|--v14|--v12] /path/to/image.ub\n");
        return 2;
    }

    QString system = QString::fromLocal8Bit(argv[full ? 2 : 1]);
    QString engine = "kcsdr_system";
    QString ui = "kcsdr_ui";
    QString fpga, rootfs, pmic, rfic;
    QStringList inputs;
    inputs << system << engine << ui;
    if (full) {
        fpga = "fpga.bit.bin";
        rootfs = "rootfs.cpio";
        pmic = "rtthread.bin";
        rfic = "HX9580_RBDrive.bin";
        inputs << fpga << rootfs << pmic << rfic;
    }
    for (const QString &input : inputs) {
        QFileInfo file(input);
        if (!file.isFile() || !file.isReadable() || file.size() == 0) {
            std::fprintf(stderr, "Missing or unreadable input: %s\n", qPrintable(input));
            return 2;
        }
    }
    if (QFileInfo::exists("sdr_908.kc")) {
        std::fprintf(stderr, "Use a new output directory.\n");
        return 2;
    }

    // The panel adds "V" to the numeric version stored on the device.
    QString version = full ? QString::fromLocal8Bit(argv[1]).mid(3) : QStringLiteral("15");
    // An empty QString omits the log and breaks the original updater's fread.
    // A single NUL reserves both zero-filled slots without any visible text.
    QString note(1, QChar(0));
    if (full && QFileInfo::exists("user-test.raw")) return 2;
    QProgressBar progress;
    Package_linux package;
    package.pack_version(version);
    package.pack_log(note, note);
    package.pack_system(system);
    package.pack_fpga(fpga);
    package.pack_rootfs(rootfs);
    package.pack_pmic(pmic);
    package.pack_rfic(rfic);
    package.pack_engine(engine);
    package.pack_ui(ui);
    package.pack_handle(&progress);
    if (QFileInfo("sdr_908.kc").size() <= 1024) return 1;
    if (full && !QFile::rename("sdr_908.kc", "user-test.raw")) return 1;
    return 0;
}
catch (const std::runtime_error &error)
{
    std::fprintf(stderr, "Packaging failed: %s\n", error.what());
    return 2;
}
