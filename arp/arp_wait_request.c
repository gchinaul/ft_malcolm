/*
 *  Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "../ft_malcolm.h"

/*
 * simple function for IP source of the user.
 * request with ARP,blocking if dont have the IP.
 * target it's option for send request.
 */
t_error_list
arp_wait_request(int socket, t_args *args) {

  t_arp_frame   frame;
  ssize_t       now;

  while (1) {

    now = recvfrom(socket, &frame, sizeof(frame), 0, NULL, NULL);
    if (now < 0) {

      if (errno == EINTR)
        continue;
      return (ERROR_RECV);
    }

    if ((size_t)now < sizeof(frame)) {
      continue;
    }

    if (ntohs(frame.ar_op) != ARP_REQUEST || frame.arp_tpa != args->src_ip) {
      continue;
    }

    printf("mac address of request: ");
    mac_print(frame.arp_sha);

    printf("\n IP address of request: %s\n",
           inet_ntoa(*(struct in_addr *)&frame.arp_tpa));

    if (args->verbose) {

      printf("Verbose target IP requested: %s, ethertype: 0x%04x\n", 
            inet_ntoa(*(struct in_addr *)&frame.arp_tpa), ntohs(frame.eth_type));
    }

    return (ERROR_COUNT);
  }
}
