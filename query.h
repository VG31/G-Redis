#pragma once

#include <stddef.h>
#include <stdint.h>

const size_t k_max_msg = 4096;

int32_t query(int fd, const char *text);