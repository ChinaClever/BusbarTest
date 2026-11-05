#ifndef YP_SERIAL_H
#define YP_SERIAL_H

#include "serialport.h"

struct sYpItem
{
    uint vol;// 电压
    uint cur; //电流
    uint pow; //功率
    uint pf; //功率因数
    uint appow; //视在功率
    uint acpow; //无功功率
    uint jfpow; //积分有功功率
    uint ele; //电能
    uint hz; //频率
    uint conner; //相位角

    uint crc;
};


class Yp_Serial : public QThread
{
    Q_OBJECT
public:
    explicit Yp_Serial(QObject *parent = nullptr);
    void init(SerialPort *s){mSerial=s;}
    bool readPacket(sYpItem &it);

protected:
    int transmit(uchar *recv);

private:
    SerialPort *mSerial;
};

#endif // YP_SERIAL_H
