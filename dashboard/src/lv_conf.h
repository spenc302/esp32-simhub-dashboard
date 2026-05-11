#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/* clang-format off */

#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN

/* Color depth: 16 (RGB565) is standard for WT32-SC01-PLUS */
#define LV_COLOR_DEPTH 16
#define LV_COLOR_16_SWAP 0

/* Memory manager settings */
#define LV_MEM_CUSTOM 0
#define LV_MEM_SIZE (64U * 1024U) /* 64KB for UI objects */
#define LV_MEM_ADR 0

/* Default font (Montserrat is great for racing dashes) */
#define LV_FONT_MONTSERRAT_12 1
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_18 1
#define LV_FONT_MONTSERRAT_24 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_MONTSERRAT_32 1
#define LV_FONT_MONTSERRAT_48 1

/* Use tick-less mode for Arduino */
#define LV_TICK_CUSTOM 1
#define LV_TICK_CUSTOM_INCLUDE "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())

#endif /*LV_CONF_H*/