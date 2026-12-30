#pragma once
#include <stddef.h>
#include <stdint.h>

int32_t read_full(int fd, char *buf, size_t n);
int32_t write_full(int fd, const char *buf, size_t n);