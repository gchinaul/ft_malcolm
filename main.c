/*
 *  Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "ft_malcolm.h"

#define ARG_USE "four arguments ./ft_malcolm [bonus -v] <source ip> <source mac address> <target ip> <target mac address>\n"

int g_sock = 1;

static void
sig_handler(int sig) {

  (void)sig;
  
  if (g_sock != -1)
    close(g_sock);

  printf("stop\n");
  exit(0);
}

static const char*
malcolm_error(t_error_list error) {

  #define ERR(name, msg) [name] = msg,

    static const char *const g_sms[ERROR_COUNT] = {

      ERROR_LIST
    };

  #undef ERR

  if (error < 0 || error >= ERROR_COUNT) {

    return ("it's not ok to create error with error. seriously");
  }

  return (g_sms[error]);
}

static int
fail(t_error_list code) {

  fprintf(stderr, "ft_malcolm: %s", malcolm_error(code));

  if (code == ERROR_USAGE) {
    fprintf(stderr, "%s", ARG_USE);
  }

  return (1);
}

int	main(int ac, char **av)
{
	t_args            args;
	t_iface           iface;
	t_arp_frame       packet;
	struct sigaction  sa;
	t_error_list      err;
 
	if (getuid() != 0)
		return (fail(ERROR_NO_ROOT));

	err = parse_args(ac, av, &args);
	if (err != ERROR_COUNT)
		return (fail(err));

	memset(&sa, 0, sizeof(sa));
	sa.sa_handler = sig_handler;
	sigaction(SIGINT, &sa, NULL);
	
  err = get_iface(&iface);
	if (err != ERROR_COUNT)
		return (fail(err));
	
  printf("Found available interface: %s\n", iface.name);
	
  g_sock = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ARP));
	if (g_sock < 0)
		return (fail(ERROR_SOCKET));
	
  arp_build(&args, &iface, &packet);
	
  err = arp_wait_request(g_sock, &args);
	if (err != ERROR_COUNT)
	{
		close(g_sock);
		return (fail(err));
	}
	
  err = arp_send(g_sock, &iface, &packet);
	if (err != ERROR_COUNT)
	{
		close(g_sock);
		return (fail(err));
	}
	
  close(g_sock);
	printf("Exiting program...\n");
	
  return (0);
}

