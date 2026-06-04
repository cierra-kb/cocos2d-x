#include "CCEGLView.h"
#include "CCDirector.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <vector>

NS_CC_BEGIN;

enum class EventType {
    kTouchBegin,
    kTouchMove,
    kTouchEnd,
    kWindowResize
};

struct Event {
    EventType type;
    union {
        struct {
            double x, y;
        } touchBegin;
        struct {
            double x, y;
        } touchMove;
        struct {
            double x, y;
        } touchEnd;
        struct {
            int width, height;
        } windowResize;
    };
};

static CCEGLView* sm_pEGLView = nullptr;
static GLFWwindow* s_pWindow = nullptr;

static int s_TouchCounter = 0;
static std::vector<Event> s_Events = {};

CCEGLView::CCEGLView() {}

CCEGLView::~CCEGLView() {
    if (s_pWindow) {
        glfwDestroyWindow(s_pWindow);
    }
}

bool CCEGLView::initGL() {
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    return true;
}

CCEGLView& CCEGLView::sharedOpenGLView() {
    if (!sm_pEGLView) {
        sm_pEGLView = new CCEGLView();
    }
    return *sm_pEGLView;
}

void CCEGLView::setFrameSize(float width, float height) {
    if (s_pWindow) {
        goto regular_routine;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    s_pWindow = glfwCreateWindow(width, height, this->getViewName(), NULL, NULL);
    glfwMakeContextCurrent(s_pWindow);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glfwSetMouseButtonCallback(s_pWindow, [](GLFWwindow*, int button, int action, int mods) {
        double x, y;
        glfwGetCursorPos(s_pWindow, &x, &y);

        if (action == GLFW_PRESS) {
            s_TouchCounter++;
            s_Events.push_back({
                .type = EventType::kTouchBegin,
                .touchBegin = {.x = x, .y = y}
            });
        } else if (action == GLFW_RELEASE) {
            s_TouchCounter--;
            s_Events.push_back({
                .type = EventType::kTouchEnd,
                .touchBegin = {.x = x, .y = y}
            });
        }
    });
    glfwSetCursorPosCallback(s_pWindow, [](GLFWwindow* window, double x, double y) {
        if (s_TouchCounter > 0) {
            s_Events.push_back({
                .type = EventType::kTouchMove,
                .touchBegin = {.x = x, .y = y}
            });
        }
    });
    glfwSetFramebufferSizeCallback(s_pWindow, [](GLFWwindow* window, int width, int height) {
        s_Events.push_back({
            .type = EventType::kWindowResize,
            .windowResize = {.width = width, .height = height}
        });
    });

regular_routine:
    CCEGLViewProtocol::setFrameSize(width, height);
}

void CCEGLView::swapBuffers() {
    glfwSwapBuffers(s_pWindow);
}

bool CCEGLView::shouldClose() {
    return glfwWindowShouldClose(s_pWindow);
}

void CCEGLView::updateInput() {
    for (auto& event : s_Events) {
        switch (event.type) {
        case EventType::kTouchBegin: {
            float x = event.touchBegin.x / CC_CONTENT_SCALE_FACTOR();
            float y = event.touchBegin.y / CC_CONTENT_SCALE_FACTOR();

            if (CCRect::CCRectContainsPoint(m_rcViewPort, CCPointMake(x, y))) {
                int id = 0;
                handleTouchesBegin(1, &id, &x, &y);
            }

            break;
        }
        case EventType::kTouchMove: {
            float x = event.touchMove.x / CC_CONTENT_SCALE_FACTOR();
            float y = event.touchMove.y / CC_CONTENT_SCALE_FACTOR();
            int id = 0;
            handleTouchesMove(1, &id, &x, &y);
            break;
        }
        case EventType::kTouchEnd: {
            float x = event.touchMove.x / CC_CONTENT_SCALE_FACTOR();
            float y = event.touchMove.y / CC_CONTENT_SCALE_FACTOR();
            int id = 0;
            handleTouchesEnd(1, &id, &x, &y);
            break;
        }
        case EventType::kWindowResize:
            setFrameSize(event.windowResize.width, event.windowResize.height);
            CCDirector::sharedDirector()->reshapeProjection(
                CCSize(event.windowResize.width, event.windowResize.height)
            );
        }
    }

    s_Events.clear();
}

void CCEGLView::end() {
    glfwSetWindowShouldClose(s_pWindow, GLFW_TRUE);
}

NS_CC_END;
