#pragma once

// The build script (tools/identify_build.py) generates version_autogen.h
// with raw GIT_* / GITHUB_* defines. BUILD_VERSION is assembled below.

#if __has_include("version_autogen.h")
#include "version_autogen.h"
#endif

#if defined(GIT_TAG)
#define BASE_BUILD_VERSION GIT_TAG

#elif defined(GIT_ANCESTOR_TAG) && defined(GIT_SHORT_SHA)
#if defined(GITHUB_PR) && defined(GITHUB_PR_HEAD_SHORT_SHA)
#define BASE_BUILD_VERSION GIT_ANCESTOR_TAG "dev-" GITHUB_PR_HEAD_SHORT_SHA " (#" GITHUB_PR ")"
#elif defined(GIT_BRANCH)
#define BASE_BUILD_VERSION GIT_ANCESTOR_TAG "dev-" GIT_SHORT_SHA " (" GIT_BRANCH ")"
#else
#define BASE_BUILD_VERSION GIT_ANCESTOR_TAG "dev-" GIT_SHORT_SHA
#endif

#elif defined(GIT_SHORT_SHA)
#if defined(GIT_BRANCH)
#define BASE_BUILD_VERSION "dev-" GIT_SHORT_SHA " (" GIT_BRANCH ")"
#else
#define BASE_BUILD_VERSION "dev-" GIT_SHORT_SHA
#endif
#elif defined(BUILD_SOURCE_ID)
#define BASE_BUILD_VERSION "source-" BUILD_SOURCE_ID
#else
#define BASE_BUILD_VERSION "unknown"
#endif

#if defined(BUILD_DIRTY) && defined(BUILD_SOURCE_ID)
#define BUILD_VERSION BASE_BUILD_VERSION "-dirty-" BUILD_SOURCE_ID
#else
#define BUILD_VERSION BASE_BUILD_VERSION
#endif
