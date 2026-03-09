#include "rtc.h"
#include "bitwise.h"
#include <minix/syslib.h>

#define TODO return -1

#define RTC_ADDR_REG 0x70
#define RTC_DATA_REG 0x71
#define RTC_REG_A 0x0A
#define RTC_REG_B 0x0B
#define RTC_REG_DAY 0x07
#define RTC_REG_MONTH 0x08
#define RTC_REG_YEAR 0x09
#define RTC_UIP_MSK (1 << 7)
#define RTC_DM_MSK (1 << 2)

static int bcd_to_bin(uint8_t bcd) {
    uint8_t left, right;

    left = (bcd >> 4) * 10;
    right = bcd & 0x0F;

    return left + right;
}

int rtc_read_date(rtc_date *date) {
    uint32_t buffer;

    if (sys_outb(RTC_ADDR_REG, RTC_REG_A)) return 1;
    if (sys_inb(RTC_DATA_REG, &buffer)) return 1;
    while (is_set(buffer, RTC_UIP_MSK)){
        tickdelay(100);
        if (sys_inb(RTC_DATA_REG, &buffer)) return 1;
    }

    if (sys_outb(RTC_ADDR_REG, RTC_REG_B)) return 1;
    if (sys_inb(RTC_DATA_REG, &buffer)) return 1;

    if (is_set(buffer, RTC_DM_MSK)){
        if (sys_outb(RTC_ADDR_REG, RTC_REG_DAY)) return 1;
        if (sys_inb(RTC_DATA_REG, &buffer)) return 1;

        date->day = buffer;

        if (sys_outb(RTC_ADDR_REG, RTC_REG_MONTH)) return 1;
        if (sys_inb(RTC_DATA_REG, &buffer)) return 1;

        date->month = buffer;

        if (sys_outb(RTC_ADDR_REG, RTC_REG_YEAR)) return 1;
        if (sys_inb(RTC_DATA_REG, &buffer)) return 1;

        date->year = buffer;
    }

    else {
        if (sys_outb(RTC_ADDR_REG, RTC_REG_DAY))
            return 1;
        if (sys_inb(RTC_DATA_REG, &buffer))
            return 1;

        date->day = bcd_to_bin(buffer);

        if (sys_outb(RTC_ADDR_REG, RTC_REG_MONTH))
            return 1;
        if (sys_inb(RTC_DATA_REG, &buffer))
            return 1;

        date->month = bcd_to_bin(buffer);

        if (sys_outb(RTC_ADDR_REG, RTC_REG_YEAR))
            return 1;
        if (sys_inb(RTC_DATA_REG, &buffer))
            return 1;

        date->year = bcd_to_bin(buffer);
    }

    return 0;
}
