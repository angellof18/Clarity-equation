/* SPDX-License-Identifier: GPL-2.0-only
 * Copyright (c) Enlightenment Development Team
 */

#ifndef EQUATION_CONFIG_H
#define EQUATION_CONFIG_H
#include <stdbool.h>
#include <limits.h>

typedef enum
{
   EQUATION_LAYOUT_SCIENTIFIC,
   EQUATION_LAYOUT_PROGRAMMER,
   EQUATION_LAYOUT_SIMPLE
} Equation_Layout;

typedef struct
{
   char path[PATH_MAX];
   char theme[PATH_MAX];
   Equation_Layout mode;
   bool degrees;
   bool animations;
} Equation_Config;

void equation_config_load(Equation_Config *config);
bool equation_config_save(const Equation_Config *config);
#endif
