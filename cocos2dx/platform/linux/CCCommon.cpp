#include "CCCommon.h"
#include "CCPlatformMacros.h"
#include <cstdarg>
#include <cstdio>

NS_CC_BEGIN;

void CCLog(const char* pszFormat, ...) {
    char szBuf[kMaxLogLen + 1];

    va_list ap;
    va_start(ap, pszFormat);
    vsnprintf(szBuf, kMaxLogLen + 1, pszFormat, ap);
    va_end(ap);

    fprintf(stderr, "%s", szBuf);
    fprintf(stderr, "\n");
    fflush(stderr);
}

NS_CC_END;
