/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved
 */

#include "../ft_malcolm.h"

t_error_list
arp_send(int socket, t_iface *iface, t_arp_frame *packet) {

  struct sockaddr_ll  saddr;

  memset(&saddr, 0, sizeof(saddr));
  saddr.sll_family = AF_PACKET;
  saddr.sll_ifindex = iface->index;
  saddr.sll_halen = 6;
  mac_copy(saddr.sll_addr, packet->eth_dhost);

  if (sendto(socket, packet, sizeof(*packet), 0,
             (struct sockaddr *)&saddr, sizeof(saddr)) < 0) {

    return (ERROR_SEND);
  }

  return (ERROR_COUNT);
}
