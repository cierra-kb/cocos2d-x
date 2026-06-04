#ifndef __CC_APPLICATION_LINUX_H__
#define  __CC_APPLICATION_LINUX_H__

#include "platform/CCApplicationProtocol.h"

NS_CC_BEGIN;

class CC_DLL CCApplication : public CCApplicationProtocol {
public:
    CCApplication();
    virtual ~CCApplication();

    static CCApplication& sharedApplication();

    int run();

    inline void setAnimationInterval(double interval) override {
        CC_UNUSED_PARAM(interval);
    }

    inline ccLanguageType getCurrentLanguage() override {
        return ccLanguageType::kLanguageEnglish;
    }

protected:
    static CCApplication* sm_pSharedApplication;
};

NS_CC_END;

#endif /* __CC_APPLICATION_LINUX_H__ */
