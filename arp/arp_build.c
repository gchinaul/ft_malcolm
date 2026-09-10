/*
* .Copyright (c) 2026 gchinaul Author. All Rights Reserved.
*/

#include "../ft_malcolm.h"

void
arp_build(t_args *args, t_iface *iface, t_arp_frame *packet) {

  memset(packet, 0, sizeof(*packet));
  mac_copy(packet->eth_dhost, args->trg_mac);
  mac_copy(packet->eth_shost, iface->mac);
  packet->eth_type = htons(ETH_P_ARP);
  packet->ar_hrd = htons(1);
  packet->ar_pro = htons(ETH_P_IP);
  packet->ar_hln = 6;
  packet->ar_pln = 4;
  packet->ar_op = htons(ARP_REPLY);
  mac_copy(packet->arp_sha, args->src_mac);
  packet->arp_spa = args->src_ip;
  mac_copy(packet->arp_tha, args->trg_mac);
  packet->arp_tpa = args->trg_ip;
}
