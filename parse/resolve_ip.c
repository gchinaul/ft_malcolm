/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "../ft_malcolm.h"

static int
looks_numeric(const char *s) {

  if (!*s) {
    return (0);
  }

  while (*s) {

    if (*s < '0' || *s > '9') {
      return (0);
    }

    s++;
  }

  return (1);
}

/*
 * data IPV4 bonus decimal accepted
 */
in_addr_t
resolve_ip(const char *str) {

  struct hostent  *host;
  in_addr_t       ip;
  unsigned long   now;

  if (looks_numeric(str)) {

    now = strtoul(str, NULL, 10);
    if (now <= 0xFFFFFFFFUL) {

      return (htonl((in_addr_t)now));
    }

    ip = inet_addr(str);
    if (ip != INADDR_NONE || !strcmp(str, "255.255.255.255")) {

      return (ip);
    }

    host = gethostbyname(str);
    if (host && host->h_addrtype == AF_INET) {

      return (*(in_addr_t *)host->h_addr);
    }
  }

  return (INADDR_NONE);
}
