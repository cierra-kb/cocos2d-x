#include "CCFileUtils.h"

#include <stdexcept>
#include <sys/stat.h>

#define __CC_PLATFORM_FILEUTILS_CPP__
#include "CCFileUtilsCommon_cpp.h"

NS_CC_BEGIN;

static CCFileUtils* s_pSharedCCFileUtils = NULL;
static std::string s_stResourcePath = "";
static std::string s_stWritablePath = "";

CCFileUtils* CCFileUtils::sharedFileUtils() {
    if (!s_pSharedCCFileUtils) {
        s_pSharedCCFileUtils = new CCFileUtils();
        char fullNameBuf[PATH_MAX] = {0};

        if (readlink("/proc/self/exe", fullNameBuf, sizeof(fullNameBuf)) <= 0) {
            throw std::runtime_error("failed to readlink /proc/self/exe");
        }

        std::string fullName(fullNameBuf);
        std::string shortName = fullName.substr(fullName.find_last_of("/"));

        s_stResourcePath = fullName.substr(0, fullName.find_last_of("/"));
        s_stResourcePath.append("/Resources");

        std::string homePath = getenv("HOME");
        homePath.append("/.config/");
        homePath.append(shortName);

        s_stWritablePath = homePath;

        struct stat sb;

        if (stat(s_stWritablePath.c_str(), &sb) != 0) {
            mkdir(s_stWritablePath.c_str(), 0744);
        }
    }
    return s_pSharedCCFileUtils;
}

void CCFileUtils::purgeFileUtils() {
    CC_SAFE_DELETE(s_pSharedCCFileUtils);
}

void CCFileUtils::purgeCachedEntries() {}

void CCFileUtils::setResourcePath(const char* pszResourcePath) {
    s_stResourcePath = pszResourcePath;
}

const char* CCFileUtils::fullPathFromRelativePath(const char* pszRelativePath, ccResolutionType* pResolution) {
    CCString* result = CCString::createWithFormat("%s/%s", s_stResourcePath.c_str(), pszRelativePath);
    *pResolution = kCCResolutioniPhone;
    return result->m_sString.c_str();
}

const char* CCFileUtils::fullPathFromRelativeFile(
    const char* pszFilename, const char* pszRelativeFile
) {
    std::string relativeFile = pszRelativeFile;
    std::string fullPath = relativeFile.substr(0, relativeFile.find_last_of("/") + 1);
    fullPath += pszFilename;

    // XXX(cierra-kb): Returning the value from std::string::c_str will not work here.
    CCString* result = CCString::createWithFormat("%s", fullPath.c_str());
    return result->m_sString.c_str();
}

unsigned char* CCFileUtils::getFileData(
    const char* pszFileName, const char* pszMode,
    unsigned long* pSize
) {
    unsigned char* buffer = NULL;

    do {
        FILE* fd = fopen(pszFileName, pszMode);

        if (!fd)
            break;

        fseek(fd, 0, SEEK_END);
        *pSize = ftell(fd);
        fseek(fd, 0, SEEK_SET);

        CCLOG("a %lu", *pSize);
        buffer = new unsigned char[*pSize];

        fread(buffer, *pSize, *pSize, fd);
        fclose(fd);
    } while (0);

    if (!buffer && isPopupNotify()) {
        // TODO(cierra-kb): this
    }

    return buffer;
}

std::string CCFileUtils::getWriteablePath() {
    return s_stWritablePath;
}

NS_CC_END;
