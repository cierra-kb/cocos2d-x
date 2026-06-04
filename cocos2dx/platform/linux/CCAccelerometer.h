#ifndef __CC_ACCELEROMETER_LINUX_H__
#define __CC_ACCELEROMETER_LINUX_H__

#include "platform/CCAccelerometerDelegate.h"

NS_CC_BEGIN;

class CC_DLL CCAccelerometer {
public:
    CCAccelerometer() {}
    ~CCAccelerometer() {}

    void setDelegate(CCAccelerometerDelegate* pDelegate) {}
    void update(double x, double y, double z, double timestamp) {}
};

NS_CC_END;

#endif /*__CC_ACCELEROMETER_LINUX_H__ */
