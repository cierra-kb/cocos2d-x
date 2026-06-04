#include "CCApplication.h"
#include "CCDirector.h"
#include "CCEGLView.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdexcept>

NS_CC_BEGIN;

CCApplication* CCApplication::sm_pSharedApplication = NULL;

CCApplication::CCApplication() {
    if (!glfwInit()) {
        throw std::runtime_error("glfwInit failed");
    }
    sm_pSharedApplication = this;
}

CCApplication::~CCApplication() {
    glfwTerminate();
    sm_pSharedApplication = NULL;
}

CCApplication& CCApplication::sharedApplication() {
    CC_ASSERT(sm_pSharedApplication);
    return *sm_pSharedApplication;
}

int CCApplication::run() {
    auto& window = CCEGLView::sharedOpenGLView();

    if (!applicationDidFinishLaunching()) {
        return 0;
    }

    while (!window.shouldClose()) {
        CCDirector::sharedDirector()->mainLoop();
        glfwPollEvents();
        window.updateInput();
    }

    return 1;
}
NS_CC_END;
