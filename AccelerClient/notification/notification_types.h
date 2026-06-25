// Copyright (c) 2012 The Chromium Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CONTENT_PUBLIC_BROWSER_NOTIFICATION_TYPES_H_
#define CONTENT_PUBLIC_BROWSER_NOTIFICATION_TYPES_H_

// This file describes various types used to describe and filter notifications
// that pass through the NotificationService.
//
// Only notifications that are fired from the content module should be here. We
// should never have a notification that is fired by the embedder and listened
// to by content.

enum NotificationType {
  NOTIFICATION_CONTENT_START = 0,

  // Special signal value to represent an interest in all notifications.
  // Not valid when posting a notification.
  NOTIFICATION_ALL = NOTIFICATION_CONTENT_START,

  // 登陆成功，不带任何参数
  NOTIFICATION_LOGIN_SUCCESS,

  // 用户注销
  NOTIFICATION_LOGOUT,

  // 加速开始
  NOTIFICATION_ACCELERATE_STARTED,

  // 加速结束
  NOTIFICATION_ACCELERATE_STOPED,

  NOTIFICATION_CONTENT_END,
};

#endif  // CONTENT_PUBLIC_BROWSER_NOTIFICATION_TYPES_H_
