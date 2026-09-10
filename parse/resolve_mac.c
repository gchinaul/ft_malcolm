/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "../ft_malcolm.h"

static int
hex_val(char c, uint8_t *value) {

  if (c >= '0' && c <= '9')
    *value = c - '0';

  else if (c >= 'a' && c <= 'f')
      *value = c - 'a' + 10;

  else if (c >= 'A' && c <= 'F')
      *value = c - 'A' + 10;

  else
    return (0);

  return (1);
}

/*
 * simple function to vlaidate format
 * format XX:XX:XX:XX:XX:XX (len + sep)
 */
int
parse_mac(const char *str, uint8_t *out) {

  uint8_t   hi;
  uint8_t   lo;
  int       i;

  if (strlen(str) != 17) {

    return (0);
  }

  i = 0;
  while (i < 6) {

    if (!hex_val(str[i * 3], &hi) || !hex_val(str[i * 3 + 1], &lo)) {

      return (0);
    }

    if (i < 5 && str[i * 3 + 2] != ':') {

      return (0);
    }

    out[i] = (uint8_t)((hi << 4) | lo);
    i++;
  }

  return (1);
}
