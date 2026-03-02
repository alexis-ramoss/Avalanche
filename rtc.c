#include "rtc.h"
#include <minix/syslib.h>
#include <minix/sysutil.h>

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
    return (bcd & 0xF) + 10 * (bcd >> 4);
 }

int rtc_read_date(rtc_date *date) { 

    uint32_t uip_reg;

    sys_outb(RTC_ADDR_REG, RTC_REG_A);
    sys_inb(RTC_DATA_REG, &uip_reg);

    while(uip_reg & RTC_UIP_MSK) {
        // TODO: add delay
        sys_outb(RTC_ADDR_REG, RTC_REG_A);
        sys_inb(RTC_DATA_REG, &uip_reg);
    }

    uint32_t dm_reg;

    sys_outb(RTC_ADDR_REG, RTC_REG_B);
    sys_inb(RTC_DATA_REG, &dm_reg);

    uint32_t day_reg;

    sys_outb(RTC_ADDR_REG, RTC_REG_DAY);
    sys_inb(RTC_DATA_REG, &day_reg);

    if(dm_reg & RTC_DM_MSK) {
        date->day = day_reg;
    } else {
        date->day = bcd_to_bin(day_reg);
    }

    uint32_t month_reg;

    sys_outb(RTC_ADDR_REG, RTC_REG_MONTH);
    sys_inb(RTC_DATA_REG, &month_reg);

    if(dm_reg & RTC_DM_MSK) {
        date->month = month_reg;
    } else {
        date->month = bcd_to_bin(month_reg);
    }

    uint32_t year_reg;

    sys_outb(RTC_ADDR_REG, RTC_REG_YEAR);
    sys_inb(RTC_DATA_REG, &year_reg);

    if(dm_reg & RTC_DM_MSK) {
        date->year = year_reg;
    } else {
        date->year = bcd_to_bin(year_reg);
    }

    return 0;
 }
