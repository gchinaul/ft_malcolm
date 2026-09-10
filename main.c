/*
 *  Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "ft_malcolm.h"

#define ARG_USE "four arguments ./ft_malcolm [bonus -v] <source ip> <source mac address> <target ip> <target mac address>\n"

const char*
malcolm_error(t_error_list error) {

  #define ERR(name, msg) msg,

    static const char *const sms[] = {

      ERROR_LIST
      ERROR_ERROR
    };

  #undef ERR

  if (error < 0 || error > ERROR_ERROR) {

    return ("it's not ok to create error with error. seriously");
  }

  return (sms[error]);
}


