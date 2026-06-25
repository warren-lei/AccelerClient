#pragma once

// 登录页面相关的消息
#define WM_CHECK_USER_ACCOUNT                  WM_USER+1
#define WM_SET_LOGIN_BUTTON_STATE              WM_USER+2
#define WM_BEGIN_CAPTCHA_LOGIN                 WM_USER+6
#define WM_AFTER_CAPTCHA_LOGIN                 WM_USER+7
#define WM_SET_MAIN_WINDOW_INFO                WM_USER+8
#define WM_SET_MEMBER_INFO                     WM_USER+10
#define WM_UPDATING_MESSAGE                    WM_USER+11
#define WM_SET_NODE_LABEL_MSG                  WM_USER+12

#define WM_SLIDERPOS                           WM_USER+101
#define WM_START_SERVICE                       WM_USER+103
#define WM_INSTALL_ADAPTER                     WM_USER+104

#define WM_ACC_RETURN                          WM_USER+107
#define WM_SHOWTASK                            WM_USER+108
#define WM_POPMOVE                             WM_USER+109
#define WM_SHOW_NOTICE_MSG                     WM_USER+111    // 公告消息