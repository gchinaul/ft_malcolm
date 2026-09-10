/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "../ft_malcolm.h"

void
mac_print(const uint8_t *mac) {

  printf("%02x:%02x:%02x:%02x:%02x:%02x",
         mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}
