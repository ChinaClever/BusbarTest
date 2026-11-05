#ifndef DEV_SOURCETHREAD_H
#define DEV_SOURCETHREAD_H

#include "dev_iprtu.h"
#include "rk_serial.h"
#include "ad_modbus.h"
#include "yp_serial.h"

class Dev_Source : public Dev_SiRtu
{
    Q_OBJECT
    explicit Dev_Source(QObject *parent = nullptr);
public:
    static Dev_Source *bulid(QObject *parent = nullptr);
    bool read();

protected:
    void init();

protected slots:
    void initFunSlot();
    bool readRk9901();
    bool readSiPdu();
    bool readYp2012();

private:
    Rk_Serial *mRk;
    Yp_Serial *mYp;

};

#endif // DEV_SOURCETHREAD_H
