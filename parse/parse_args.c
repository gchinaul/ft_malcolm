/*
 * Copyright (c) 2026 gchinaul Author. All Rights Reserved.
 */

#include "../ft_malcolm.h"

t_error_list
parse_args(int ac, char **av, t_args *args) {

  int   i;

  memset(args, 0, sizeof(*args));
  i = 1;

  if (ac >= 2 && !strcmp(av[1], "-v")) {
    args->verbose = true;
    i++;
  }

  if (ac != i + 4) {
    return (ERROR_USAGE);
  }

  args->src_ip = resolve_ip(av[i]);
  if (args->src_ip == INADDR_NONE) {

    return (ERROR_INVALID_IP);
  }

  if (!parse_mac(av[i + 1], args->src_mac)) {
    return (ERROR_INVALID_MAC);
  }

  args->trg_ip = resolve_ip(av[i + 2]);
  if(args->trg_ip == INADDR_NONE) {

    return (ERROR_INVALID_IP);
  }

  if (!parse_mac(av[i + 3], args->trg_mac)) {
    return (ERROR_INVALID_MAC);
  }

  return (ERROR_COUNT);
}
