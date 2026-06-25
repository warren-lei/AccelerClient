// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef BASE_BASE_EXPORT_H_
#define BASE_BASE_EXPORT_H_
#pragma once

//#define BASE_USE_STATICLIB
#if defined(WIN32) && (!defined(BASE_USE_STATICLIB))	// WIN32 & Use DLL(not StaticLib)
#	ifdef BASE_API_EXPORTS
#		define BASE_EXPORT		__declspec(dllexport)
#	else
#		define BASE_EXPORT		__declspec(dllimport)
#	endif
#else			//linux/unix or StaticLib
#define BASE_EXPORT
#endif

#pragma warning(disable:4251)

#endif  // BASE_BASE_EXPORT_H_
