#pragma once
#include <cstdint>
struct gdt {
  unsigned int base;
  unsigned short limit;
} __attribute__((packed));

struct gdt_data {

} __attribute((packed));

void load_gdt(struct gdt *);
