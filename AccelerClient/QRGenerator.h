#pragma once
#include "stdafx.h"
#include <string.h>
#include <errno.h>
#include <conio.h>
#include <ctype.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <wchar.h>

#ifdef QRGENERATOR_EXPORTS
#define  QRGENERATORAPI __declspec(dllexport)
#else
#define  QRGENERATORAPI __declspec(dllimport)
#endif

QRGENERATORAPI void QRGenerator(const char* szSourceSring, const char* szFileName);