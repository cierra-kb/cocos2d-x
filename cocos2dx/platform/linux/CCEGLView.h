#ifndef __CC_EGLVIEW_LINUX_H__
#define  __CC_EGLVIEW_LINUX_H__

#include "platform/CCEGLViewProtocol.h"

NS_CC_BEGIN;

class CC_DLL CCEGLView : public CCEGLViewProtocol {
public:
    CCEGLView();
    virtual ~CCEGLView();

    virtual void    end();
    virtual bool    isOpenGLReady() { return true; }
    virtual void    swapBuffers();
    virtual void    setIMEKeyboardState(bool bOpen) { }
    static CCEGLView& sharedOpenGLView();

    virtual void setFrameSize(float width, float height);
    bool shouldClose();
    void updateInput();
private:
    bool initGL();
    void destroyGL();
};

NS_CC_END;

#endif /* __CC_EGLVIEW_LINUX_H__ */
