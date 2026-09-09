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
  ERR(ERROR_ARG,        "error with the following arguments\n") \
  ERR()

#define ERR(msg, name) name,

typedef enum {

  ERROR_LIST
  ERROR_NONE
} t_error_list;

#undef ERR


#endif
