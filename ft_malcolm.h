/**
 *  Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */
#ifndef FT_MALCOLM_H
#define FT_MALCOLM_H

/**
 *  stdio.h : input/output
 *  unistd.h :  basic POSIX system calls (file descriptor)
 *  string.h :  string manipulation, memory block operation
 *  stdlib.h :  dynamic memory management, process control
 *  stdbool.h : booleans types
 *  errno.h : track system call errors global errno
 *  signal.h :  signal management interception using function
 *  netdb.h : structures and functions hostname resolution (DNS gethostbyname)
 *  sys/types.h : data types utilized kernel, sockets
 *  sys/ioctl.h : hardware device network interface control operation
 *  ifaddrs.h : getifaddrs and freeifaddrs retrieve, analyze network interface add on the host
 *  sys/socket.h : socket creation, config, management APIs
 *  arpa/inet.h : Handles IP addr formatting byte-order conv
 *  netinet/in.h : internet add def struct and standard network constant
 *  net/if.h : def related to network interface struct (if_nametoindex)
 *  linux/if_ether.h : ethernet frame headers and layer-2 protocol, notability ETH_P_ARP define
 *  netpacket/packet.h : link layer struct (sockaddr_ll) for raw packet transmiss specific MAC interface under AF_PACKET
 */
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <errno.h>
#include <signal.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/ioctl.h>
#include <ifaddrs.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <net/if.h>
#include <linux/if_ether.h>
#include <netpacket/packet.h>

/**
 *  for MAC addr
 *  ARP_REQUEST : you have this IP ?
 *  ARP_REPLY : hello it's my IP
 */
#define ARP_REQUEST 1
#define ARP_REPLY 2

#define ERROR_LIST \
  ERR(ERROR_ARG,          "error with the following arguments\n") \
  ERR(ERROR_NO_ROOT,      "error getuid() != 0\n") \
  ERR(ERROR_USAGE,        "error bad number / format arg\n") \
  ERR(ERROR_INVALID_IP,   "error resolve_ip()\n") \
  ERR(ERROR_INVALID_MAC,  "error parse_map()\n") \
  ERR(ERROR_NO_IFACE,           "error get_iface() can't use user interface\n") \
  ERR(ERROR_SOCKET,       "error socket\n") \
  ERR(ERROR_RECV,         "error recvfrom() in wait_for_request()\n") \
  ERR(ERROR_SEND,         "error sendto() in send_reply()\n") \
  ERR(ERROR_GETIFADDRS,   "error getifaddrs() syscall ?\n") \
  ERR(ERROR_IFACE_INDEX,  "error if_nametoindex() send 0 (bad) for interface\n") \

#define ERR(name, msg) name,

typedef enum {

  ERROR_LIST
  ERROR_COUNT
} t_error_list;

#undef ERR

typedef struct s_args
{
  in_addr_t   src_ip;
  uint8_t     src_mac[6];
  in_addr_t   trg_ip;
  uint8_t     trg_mac[6];
  bool        verbose;
} t_args;

typedef struct __attribute__((packed)) s_arp_frame
{
  uint8_t     eth_dhost[6];
  uint8_t     eth_shost[6];
  uint16_t    eth_type;
  /* RFC 826 ar$ */
  uint16_t    ar_hrd;
  uint16_t    ar_pro;
  uint8_t     ar_hln;
  uint8_t     ar_pln;
  uint16_t    ar_op;
  uint8_t     arp_sha[6];
  in_addr_t   arp_spa;
  uint8_t     arp_tha[6];
  in_addr_t   arp_tpa;
} t_arp_frame;

typedef struct s_iface
{
  char    name[IFNAMSIZ];
  int     index;
  uint8_t mac[6];
} t_iface;

/* parse.c */
t_error_list	parse_args(int ac, char **av, t_args *args);
int				parse_mac(const char *str, uint8_t *out);
in_addr_t		resolve_ip(const char *str);
 
/* utils.c */
void			mac_copy(uint8_t *dst, const uint8_t *src);
void			mac_print(const uint8_t *mac);
 
/* iface.c */
t_error_list	get_iface(t_iface *iface);
 
/* arp.c */
void			arp_build(t_args *args, t_iface *iface, t_arp_frame *packet);
t_error_list	arp_wait_request(int socket, t_args *args);
t_error_list	arp_send(int sock, t_iface *iface, t_arp_frame *packet);

#endif
