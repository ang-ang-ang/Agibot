#pragma once

#include "common/types.h"

#define GDK_MAJOR_VERSION 2
#define GDK_MINOR_VERSION 6
#define GDK_PATCH_VERSION 3

// 声明版本检查函数，用于检查编译时和运行时版本是否匹配
int VersionCheck(int major_version, int minor_version, int patch_version);

static int res =
    VersionCheck(GDK_MAJOR_VERSION, GDK_MINOR_VERSION, GDK_PATCH_VERSION);
