/*
 * Copyright (c) 2023-2025, ArtInChip Technology Co., Ltd
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Authors: Huahui Mai <huahui.mai@artinchip.com>
 */

#include "panel_com.h"
#include "panel_dsi.h"

#define PNALE_ENABLE_PIN   ""
#define PNALE_RESET_PIN    "PA.4"

static struct gpio_desc reset_gpio;

static void panel_gpio_init(struct aic_panel *panel)
{
    panel_get_gpio(&reset_gpio, PNALE_RESET_PIN);

    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(5);
    panel_gpio_set_value(&reset_gpio, 0);
    aic_delay_ms(10);
    panel_gpio_set_value(&reset_gpio, 1);
    aic_delay_ms(120);
}


static int panel_enable(struct aic_panel *panel)
{
    int ret;

    panel_gpio_init(panel);
    
    panel_di_enable(panel, 0);
    panel_dsi_send_perpare(panel);

    panel_dsi_dcs_send_seq(panel, 0x01, 0x00);
    aic_delay_ms(200);
//Stop reload
    panel_dsi_dcs_send_seq(panel, 0xB0, 0x5A);
//Bank 4
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x04);
    panel_dsi_dcs_send_seq(panel, 0x00, 0x3F);
//Bank 7
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x07);
    panel_dsi_dcs_send_seq(panel, 0x0C, 0x0D);
    panel_dsi_dcs_send_seq(panel, 0x0D, 0xCA);
//Bank 6
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x06);
    panel_dsi_dcs_send_seq(panel, 0x00, 0xF9);
    panel_dsi_dcs_send_seq(panel, 0x01, 0x37);
    panel_dsi_dcs_send_seq(panel, 0x02, 0x73);
    panel_dsi_dcs_send_seq(panel, 0x03, 0xB3);
    panel_dsi_dcs_send_seq(panel, 0x04, 0x29);
    panel_dsi_dcs_send_seq(panel, 0x05, 0x80);
    panel_dsi_dcs_send_seq(panel, 0x06, 0x07);
    panel_dsi_dcs_send_seq(panel, 0x07, 0x8A);
    panel_dsi_dcs_send_seq(panel, 0x08, 0x8D);
    panel_dsi_dcs_send_seq(panel, 0x09, 0xBF);
    panel_dsi_dcs_send_seq(panel, 0x0A, 0x69);
    panel_dsi_dcs_send_seq(panel, 0x0B, 0xFE);
//Bank 8
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x08);
    panel_dsi_dcs_send_seq(panel, 0x00, 0xDE);
    panel_dsi_dcs_send_seq(panel, 0x01, 0x80);
    panel_dsi_dcs_send_seq(panel, 0x02, 0x80);
    panel_dsi_dcs_send_seq(panel, 0x03, 0xF0);
    panel_dsi_dcs_send_seq(panel, 0x04, 0xD9);
    panel_dsi_dcs_send_seq(panel, 0x05, 0xC8);
    panel_dsi_dcs_send_seq(panel, 0x06, 0xBA);
    panel_dsi_dcs_send_seq(panel, 0x07, 0xAF);
    panel_dsi_dcs_send_seq(panel, 0x08, 0xA6);
    panel_dsi_dcs_send_seq(panel, 0x09, 0x9E);
    panel_dsi_dcs_send_seq(panel, 0x0A, 0x98);
    panel_dsi_dcs_send_seq(panel, 0x0B, 0x92);
    panel_dsi_dcs_send_seq(panel, 0x0C, 0x8D);
    panel_dsi_dcs_send_seq(panel, 0x0D, 0x88);
    panel_dsi_dcs_send_seq(panel, 0x0E, 0x84);
    panel_dsi_dcs_send_seq(panel, 0x0F, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0x10, 0x6F);
    panel_dsi_dcs_send_seq(panel, 0x11, 0xE6);
    panel_dsi_dcs_send_seq(panel, 0x12, 0xF0);
    panel_dsi_dcs_send_seq(panel, 0x13, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0x14, 0xCC);
    panel_dsi_dcs_send_seq(panel, 0x15, 0x0C);
    panel_dsi_dcs_send_seq(panel, 0x16, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0x17, 0x6F);
    panel_dsi_dcs_send_seq(panel, 0x18, 0xA6);
    panel_dsi_dcs_send_seq(panel, 0x19, 0xF0);
    panel_dsi_dcs_send_seq(panel, 0x1A, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0x1B, 0x0F);
    panel_dsi_dcs_send_seq(panel, 0x1C, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x1D, 0x0F);
    panel_dsi_dcs_send_seq(panel, 0x1E, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x1F, 0xFC);
    panel_dsi_dcs_send_seq(panel, 0x20, 0xFF);
//Bank 9
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x09);
    panel_dsi_dcs_send_seq(panel, 0x00, 0x35);
    panel_dsi_dcs_send_seq(panel, 0x01, 0x4C);
    panel_dsi_dcs_send_seq(panel, 0x02, 0x9E);
    panel_dsi_dcs_send_seq(panel, 0x03, 0xA6);
    panel_dsi_dcs_send_seq(panel, 0x04, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x05, 0x9D);
    panel_dsi_dcs_send_seq(panel, 0x06, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x07, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x08, 0xB8);
    panel_dsi_dcs_send_seq(panel, 0x09, 0xDD);
    panel_dsi_dcs_send_seq(panel, 0x0A, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x0B, 0x37);
    panel_dsi_dcs_send_seq(panel, 0x0C, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x0D, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x0E, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x0F, 0x90);
    panel_dsi_dcs_send_seq(panel, 0x10, 0x91);
    panel_dsi_dcs_send_seq(panel, 0x11, 0xC9);
    panel_dsi_dcs_send_seq(panel, 0x12, 0xC8);
    panel_dsi_dcs_send_seq(panel, 0x13, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x14, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x15, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x16, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x17, 0x37);
    panel_dsi_dcs_send_seq(panel, 0x18, 0x40);
    panel_dsi_dcs_send_seq(panel, 0x19, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x1A, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x1B, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x1C, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x1D, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x1E, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x1F, 0xB7);
    panel_dsi_dcs_send_seq(panel, 0x20, 0xDB);
    panel_dsi_dcs_send_seq(panel, 0x21, 0xED);
    panel_dsi_dcs_send_seq(panel, 0x22, 0xE6);
    panel_dsi_dcs_send_seq(panel, 0x23, 0xE6);
    panel_dsi_dcs_send_seq(panel, 0x24, 0xE6);
    panel_dsi_dcs_send_seq(panel, 0x25, 0x76);
    panel_dsi_dcs_send_seq(panel, 0x26, 0xBB);
    panel_dsi_dcs_send_seq(panel, 0x27, 0xDD);
    panel_dsi_dcs_send_seq(panel, 0x28, 0x6E);
    panel_dsi_dcs_send_seq(panel, 0x29, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x2A, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x2B, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x2C, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x2D, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x2E, 0x99);
    panel_dsi_dcs_send_seq(panel, 0x2F, 0x4C);
    panel_dsi_dcs_send_seq(panel, 0x30, 0x26);
    panel_dsi_dcs_send_seq(panel, 0x31, 0x93);
    panel_dsi_dcs_send_seq(panel, 0x32, 0xC9);
    panel_dsi_dcs_send_seq(panel, 0x33, 0x64);
    panel_dsi_dcs_send_seq(panel, 0x34, 0x32);
    panel_dsi_dcs_send_seq(panel, 0x35, 0x99);
    panel_dsi_dcs_send_seq(panel, 0x36, 0x4C);
    panel_dsi_dcs_send_seq(panel, 0x37, 0x06);
    panel_dsi_dcs_send_seq(panel, 0x38, 0x40);
    panel_dsi_dcs_send_seq(panel, 0x39, 0x0A);
    panel_dsi_dcs_send_seq(panel, 0x3A, 0x0F);
    panel_dsi_dcs_send_seq(panel, 0x3B, 0x0C);
    panel_dsi_dcs_send_seq(panel, 0x3C, 0x82);
    panel_dsi_dcs_send_seq(panel, 0x3D, 0xDE);
    panel_dsi_dcs_send_seq(panel, 0x3E, 0xF9);
    panel_dsi_dcs_send_seq(panel, 0x3F, 0xD6);
    panel_dsi_dcs_send_seq(panel, 0x40, 0x19);
    panel_dsi_dcs_send_seq(panel, 0x41, 0x5F);
    panel_dsi_dcs_send_seq(panel, 0x42, 0x5B);
    panel_dsi_dcs_send_seq(panel, 0x43, 0x23);
    panel_dsi_dcs_send_seq(panel, 0x44, 0x94);
    panel_dsi_dcs_send_seq(panel, 0x45, 0x10);
    panel_dsi_dcs_send_seq(panel, 0x46, 0x42);
    panel_dsi_dcs_send_seq(panel, 0x47, 0x08);
    panel_dsi_dcs_send_seq(panel, 0x48, 0x20);
    panel_dsi_dcs_send_seq(panel, 0x49, 0xE8);
    panel_dsi_dcs_send_seq(panel, 0x4A, 0x8D);
    panel_dsi_dcs_send_seq(panel, 0x4B, 0x2D);
    panel_dsi_dcs_send_seq(panel, 0x4C, 0x95);
    panel_dsi_dcs_send_seq(panel, 0x4D, 0xD0);
    panel_dsi_dcs_send_seq(panel, 0x4E, 0x31);
    panel_dsi_dcs_send_seq(panel, 0x4F, 0x25);
    panel_dsi_dcs_send_seq(panel, 0x50, 0x02);
    panel_dsi_dcs_send_seq(panel, 0x51, 0x09);
    panel_dsi_dcs_send_seq(panel, 0x52, 0x21);
    panel_dsi_dcs_send_seq(panel, 0x53, 0x84);
    panel_dsi_dcs_send_seq(panel, 0x54, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x55, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x56, 0xF0);
    panel_dsi_dcs_send_seq(panel, 0x57, 0x04);
    panel_dsi_dcs_send_seq(panel, 0x58, 0xFD);
    panel_dsi_dcs_send_seq(panel, 0x59, 0xFF);
//Blank 10
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x0A);
    panel_dsi_dcs_send_seq(panel, 0x00, 0xC1);
    panel_dsi_dcs_send_seq(panel, 0x01, 0x03);
    panel_dsi_dcs_send_seq(panel, 0x02, 0xF8);
    panel_dsi_dcs_send_seq(panel, 0x03, 0x38);
    panel_dsi_dcs_send_seq(panel, 0x04, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x05, 0xFD);
    panel_dsi_dcs_send_seq(panel, 0x06, 0x15);
    panel_dsi_dcs_send_seq(panel, 0x07, 0x02);
    panel_dsi_dcs_send_seq(panel, 0x08, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x09, 0x60);
    panel_dsi_dcs_send_seq(panel, 0x0A, 0xE2);
    panel_dsi_dcs_send_seq(panel, 0x0B, 0x9F);
    panel_dsi_dcs_send_seq(panel, 0x0C, 0x7F);
    panel_dsi_dcs_send_seq(panel, 0x0D, 0x68);
    panel_dsi_dcs_send_seq(panel, 0x0E, 0xC3);
    panel_dsi_dcs_send_seq(panel, 0x0F, 0x3F);
    panel_dsi_dcs_send_seq(panel, 0x10, 0x07);
    panel_dsi_dcs_send_seq(panel, 0x11, 0xC5);
    panel_dsi_dcs_send_seq(panel, 0x12, 0xC4);
    panel_dsi_dcs_send_seq(panel, 0x13, 0xFE);
    panel_dsi_dcs_send_seq(panel, 0x14, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x15, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x16, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x17, 0x27);
    panel_dsi_dcs_send_seq(panel, 0x18, 0x00);
    panel_dsi_dcs_send_seq(panel, 0x19, 0xE0);
    panel_dsi_dcs_send_seq(panel, 0x1A, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x1B, 0xFC);
    panel_dsi_dcs_send_seq(panel, 0x1C, 0xAB);
    panel_dsi_dcs_send_seq(panel, 0x1D, 0x74);
    panel_dsi_dcs_send_seq(panel, 0x1E, 0xF0);
    panel_dsi_dcs_send_seq(panel, 0x1F, 0xE0);
    panel_dsi_dcs_send_seq(panel, 0x20, 0x05);
    panel_dsi_dcs_send_seq(panel, 0x21, 0xF0);
    panel_dsi_dcs_send_seq(panel, 0x22, 0x23);
    panel_dsi_dcs_send_seq(panel, 0x23, 0x1E);
    panel_dsi_dcs_send_seq(panel, 0x24, 0xEF);
    panel_dsi_dcs_send_seq(panel, 0x25, 0x20);
    panel_dsi_dcs_send_seq(panel, 0x26, 0x80);
    panel_dsi_dcs_send_seq(panel, 0x27, 0xC2);
    panel_dsi_dcs_send_seq(panel, 0x28, 0x01);
    panel_dsi_dcs_send_seq(panel, 0x29, 0x19);
    panel_dsi_dcs_send_seq(panel, 0x2A, 0x7E);
    panel_dsi_dcs_send_seq(panel, 0x2B, 0x33);
    panel_dsi_dcs_send_seq(panel, 0x2C, 0x16);
    panel_dsi_dcs_send_seq(panel, 0x2D, 0xEE);
    panel_dsi_dcs_send_seq(panel, 0x2E, 0x0F);
    panel_dsi_dcs_send_seq(panel, 0x2F, 0x63);
    panel_dsi_dcs_send_seq(panel, 0x30, 0xA0);
    panel_dsi_dcs_send_seq(panel, 0x31, 0x06);
    panel_dsi_dcs_send_seq(panel, 0x32, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0x33, 0xFF);
    panel_dsi_dcs_send_seq(panel, 0x34, 0xEF);
    panel_dsi_dcs_send_seq(panel, 0x35, 0xFF);
//Stop reload off
    panel_dsi_dcs_send_seq(panel, 0xB1, 0x00);
//Stop reload off
    panel_dsi_dcs_send_seq(panel, 0xB1, 0xA5);

    panel_dsi_dcs_send_seq(panel, 0x11, 0x00);
    aic_delay_ms(20);
    panel_dsi_dcs_send_seq(panel, 0xB7, 0x59, 0x02);

    ret = panel_dsi_dcs_exit_sleep_mode(panel);
    if (ret < 0) {
        printf("Failed to exit sleep mode: %d\n", ret);
        return ret;
    }
    aic_delay_ms(120);

    ret = panel_dsi_dcs_set_display_on(panel);
    if (ret < 0) {
        printf("Failed to set display on: %d\n", ret);
        return ret;
    }
    aic_delay_ms(20);

    panel_dsi_setup_realmode(panel);

    panel_de_timing_enable(panel, 0);
    panel_backlight_enable(panel, 0);
    return 0;
}

static struct aic_panel_funcs panel_funcs = {
    .disable = panel_default_disable,
    .unprepare = panel_default_unprepare,
    .prepare = panel_default_prepare,
    .enable = panel_enable,
    .register_callback = panel_register_callback,
};

static struct display_timing ota7290_timing = {
    .pixelclock = 94000000,
    .hactive = 480,
    .hfront_porch = 150,
    .hback_porch = 120,
    .hsync_len = 40,
    .vactive = 1920,
    .vfront_porch = 12,
    .vback_porch = 23,
    .vsync_len = 10,
};

struct panel_dsi dsi = {
    .mode = DSI_MOD_VID_BURST,
    .format = DSI_FMT_RGB888,
    .lane_num = 4,
};

struct aic_panel dsi_ota7290 = {
    .name = "panel-ota7290",
    .timings = &ota7290_timing,
    .funcs = &panel_funcs,
    .dsi = &dsi,
    .connector_type = AIC_MIPI_COM,
};
