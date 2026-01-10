/**
 * \copyright Copyright (c) 2021, Buildstorm Pvt Ltd
 *
 * \file lib_print.h
 * \brief
 *
 */

#ifndef _LIB_PRINT_H_
#define _LIB_PRINT_H_

/* Includes ------------------------------------------------------------------*/

#include "lib_utils.h"

#define print_info(var_arg_list...) printf("\n\r[%s] ", __func__), printf(var_arg_list)
#define println(var_arg_list...) printf("\n\r"), printf(var_arg_list)

#endif