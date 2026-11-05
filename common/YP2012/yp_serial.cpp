#include "yp_serial.h"

Yp_Serial::Yp_Serial(QObject *parent) : QThread(parent)
{
    mSerial = nullptr;
}

int Yp_Serial::transmit(uchar *recv)
{
    if(!mSerial) return 0;
    static uchar sent[] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x14, 0x45, 0xC5};
    int len = mSerial->transmit(sent, sizeof(sent), recv, 1);
    if(len < 10) { qDebug() << " Yp_Serial read len err" << len; return 0; }
    //else if(memcmp(sent, recv, 3)) { qDebug() << " Yp_Serial read Data err" << len; return 0; }
    return len;
}

bool Yp_Serial::readPacket(sYpItem &it)
{
    bool ret = true;
    static uchar recv[2048] = {0};
    int len = transmit(recv);
    if(len > 0) {
        const quint8* p = static_cast<const quint8*>(recv);

        // 可选：验证地址、功能码
        quint8 addr = p[0];
        quint8 func = p[1];
        if (func != 0x03) { qWarning() << "unexpected func" << func; return false; }

        quint8 byteCount = p[2];          // 0x28 = 40
        int dataLen = byteCount;
        int expectedLen = 3 + dataLen + 2; // 头3 + 数据 + CRC2
        if (len < expectedLen) { qWarning() << "frame too short"; return false; }

        // 取数据区
        QByteArray data(reinterpret_cast<const char*>(p + 3), dataLen);

        QDataStream rxStream(&data, QIODevice::ReadOnly);
        rxStream.setByteOrder(QDataStream::BigEndian);
        rxStream >> it.vol >> it.cur >> it.pow >> it.pf
               >> it.hz >> it.appow >> it.acpow >> it.jfpow >> it.ele
                 >> it.conner >> it.crc;

//        qDebug().nospace()
//            << "vol="     << it.vol
//            << " cur="    << it.cur
//            << " pow="    << it.pow
//            << " pf="     << it.pf
//            << " appow="  << it.appow
//            << " acpow="  << it.acpow
//            << " jfpow="  << it.jfpow
//            << " ele="    << it.ele
//            << " hz="     << it.hz
//            << " conner=" << it.conner
//            << " crc="    << it.crc;
    } else ret = false;

    return ret;
}

