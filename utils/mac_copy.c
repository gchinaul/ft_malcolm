/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved
 */

#include "../ft_malcolm.h"

void
mac_copy(uint8_t *dst, const uint8_t *src) {

  int i;

  i = 0;
  while (i < 6) {

    dst[i] = src[i];
    i++;
  }
}
