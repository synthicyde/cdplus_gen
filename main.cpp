#include "mainwindow.h"
#include "packet.h"
#include "info_cdp.h"
#include <cstdio>

#include <QApplication>

int main(int argc, char *argv[])
{
    Bytes data{0x4F, 0x2E, 0x53, 0x2E, 0x54};
    Packet date{0x0C, data};

    Bytes result = makeInfoCdp("0090", "ABC123", 4, 2, 1, "JP", 23, 45);

    for (auto b : result) {
        std::printf("%02X ", b);
    }

    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}