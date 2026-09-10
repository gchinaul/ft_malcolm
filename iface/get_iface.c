/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "../ft_malcolm.h"

static void
copy_name(char *dst, const char *src) {

  size_t  len;

  len = strlen(src);
  if (len >= IFNAMSIZ) {

    len = IFNAMSIZ - 1;
  }

  memcpy(dst, src, len);
  dst[len] = '\0';
}

/*
 *  simple function choose interface
 *  take first one (no loopback)
 *  active interface (UP + RUNNING)
 *  with address of vlaid link level
 *  source MAX and index used
 */
t_error_list
get_iface(t_iface *iface) {

  struct ifaddrs      *addrs;
  struct ifaddrs      *it;
  struct sockaddr_ll  *ll;

  if (getifaddrs(&addrs) < 0) {

    return (ERROR_GETIFADDRS);
  }

  it = addrs;
  while (it) {

    if (it->ifa_addr && it->ifa_addr->sa_family == AF_PACKET
      && strcmp(it->ifa_name, "lo") != 0
      && (it->ifa_flags & IFF_UP) && (it->ifa_flags & IFF_RUNNING)) {

      ll = (struct sockaddr_ll *)it->ifa_addr;
      if (ll->sll_halen == 6) {

        mac_copy(iface->mac, ll->sll_addr);
        copy_name(iface->name, it->ifa_name);
        iface->index = if_nametoindex(it->ifa_name);
        freeifaddrs(addrs);

        if (iface->index == 0) {

          return (ERROR_IFACE_INDEX);
        }

        return (ERROR_COUNT);
      }
    }

    it = it->ifa_next;
  }

  freeifaddrs(addrs);
  return (ERROR_NO_IFACE);
}
