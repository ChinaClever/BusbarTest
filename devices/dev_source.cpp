/*
 *
 *  Created on: 2021年1月1日
 *      Author: Lzy
 */
#include "dev_source.h"

Dev_Source::Dev_Source(QObject *parent) : Dev_SiRtu(parent)
{
    mRk = new Rk_Serial(this);
    mYp = new Yp_Serial(this);
    mDev = sDataPacket::bulid()->getDev(0);
    init();
    QTimer::singleShot(850,this,SLOT(initFunSlot()));
}

Dev_Source *Dev_Source::bulid(QObject *parent)
{
    static Dev_Source* sington = nullptr;
    if(sington == nullptr)
        sington = new Dev_Source(parent);
    return sington;
}

void Dev_Source::initFunSlot()
{
    setModbus(0);
    mRk->init(mItem->coms.source);
    mYp->init(mItem->coms.source);
}

void Dev_Source::init()
{
    mDev->id = 1;
    sDevType *dev = &(mDev->devType);
    dev->version = 1; //
}

bool Dev_Source::readRk9901()
{
    sRkItem rkIt;
#if TEST1_TEST2
    mItem->coms.source->setBaudRate(4800);
    bool ret = mRk->readPacket(rkIt);

    if(ret) {
        int curUnit = 100;
        if(rkIt.curUnit) curUnit *= 100;
        sObjData *obj = &(mDev->line);
        for(int i=0; i<9; ++i) {
            obj->vol.value[i] = rkIt.vol;
            obj->cur.value[i] = rkIt.cur;
            obj->pow[i] = rkIt.pow/1000;//有功功率
            obj->hz[i] = rkIt.hz;
            obj->pf[i] = rkIt.pf;
//            obj->cur.value[i] = rkIt.cur / curUnit;
//            obj->pow[i] = rkIt.pow / 1000;
//            obj->hz[i] = rkIt.hz / 100;
//            obj->pf[i] = rkIt.pf / 10;
        }
        obj->size = 3;
    } else {
        QString str = tr("比对源PK9901数据读取失败，质检结束");
        mPacket->updatePro(str, ret);
    }
#else
    mItem->coms.source->setBaudRate(9600);
    bool ret = mRk->readPacket1(rkIt);

    if(ret) {
        sObjData *obj = &(mDev->line);
        for(int i=0; i<3; ++i) {
            obj->vol.value[i] = rkIt.vola[i];
            obj->cur.value[i] = rkIt.cura[i]/10;
            obj->pow[i] = rkIt.powa[i]/1000;//有功功率
            // obj->hz[i] = rkIt.hz;
            //            obj->cur.value[i] = rkIt.cur / curUnit;
            //            obj->pow[i] = rkIt.pow / 1000;
            //            obj->hz[i] = rkIt.hz / 100;
            //            obj->pf[i] = rkIt.pf / 10;
        }
        obj->size = 3;
    } else {
        QString str = tr("比对源PK9901数据读取失败，质检结束");
        mPacket->updatePro(str, ret);
    }
#endif

    return ret;
}

bool Dev_Source::readYp2012()
{
    sYpItem ypIt;
    mItem->coms.source->setBaudRate(9600);
    bool ret = mYp->readPacket(ypIt);
    if(ret) {
        sObjData *obj = &(mDev->line);
        for(int i=0; i<9; ++i) {
            obj->vol.value[i] = ypIt.vol / 100;
            obj->cur.value[i] = ypIt.cur;
            obj->pow[i] = ypIt.pow / 1000;
            obj->hz[i] = ypIt.hz / 1000;
            obj->pf[i] = ypIt.pf * 100/ 1000;
//            qDebug().nospace() << "vol=" << obj->vol.value[i] << " cur=" << obj->cur.value[i]
//                               << " pow=" << obj->pow[i] << " pf=" << obj->pf[i]
//                               << " hz=" << obj->hz[i];
        }
        obj->size = 3;
    } else {
        QString str = tr("比对源YP2012数据读取失败，质检结束");
        mPacket->updatePro(str, ret);
    }

    return ret;
}

bool Dev_Source::readSiPdu()
{
    bool ret = true;
    for(int i=0; i<3; ++i) {
        ret = readPduData();
        if(ret) break; else mModbus->changeBaudRate();
    }

    if(!ret) {
        QString str = tr("比对源SI-PDU数据读取失败，质检结束");
        mPacket->updatePro(str, ret);
    }

    return ret;
}

bool Dev_Source::read()
{
    bool ret = false;
    if(mItem->vref==0) {
        ret = readRk9901();
    }else if(mItem->vref==1){
        ret = readSiPdu();
    }
    return ret;
}
