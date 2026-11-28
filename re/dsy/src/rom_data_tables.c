/**
 * @file rom_data_tables.c
 * @brief Documented ROM Header, Font/Icon/Pattern Tables (CS=0xEAAF) & String Pools
 *
 * Extracted directly from firmware/dsy_80186.bin (131,072 bytes, 0xE0000..0xFFFFF).
 * Covers every non-code data region in the ROM:
 *   1. ROM Header & Interleaved Copyright   : 0xE0000..0xE005F (96 bytes)
 *   2. CS=0xEAAF Graphics & Font Data Pool  : 0xEAAF0..0xECD3F (8,784 bytes)
 *        - 0xEAAF0..0xEAAF F (EAAF:0000): Video plane far pointers (4 entries)
 *        - 0xEAB00..0xEAB1F (EAAF:0010): Screen & graticule rectangles (4 entries)
 *        - 0xEAB20..0xEAB4F (EAAF:0030): Bitmask lookup tables
 *        - 0xEAB50..0xEB92F (EAAF:0060): UI icon bitmaps, stipple patterns & ptr tables
 *        - 0xEB930..0xECD3F (EAAF:0E40): 10x16-bit (20 B/glyph) ASCII/symbol bitmap font
 *   3. Diagnostic Test Name String Pool     : 0xED444..0xED7AF (876 bytes)
 *   4. Easter Egg Contributor Credits Pool  : 0xED88E..0xEF15F (6,354 bytes)
 *   5. Diagnostic Error & FRU String Pools  : 0xEF6D0..0xEF7EF, 0xF0224..0xF028F, 0xF08E5..0xF0B0F
 *   6. Per-Module CS-Relative String & Constant Pools
 */

#include "hw_regs.h"

/* ============================================================================
 * 1. ROM Header & Interleaved EPROM Metadata (0xE0000..0xE005F, 96 bytes)
 *    Even EPROM U612 (160-5503-02): Fletcher-16 = 0x1539, tag = 0xF8
 *    Odd  EPROM U602 (160-5502-02): Fletcher-16 = 0x1FE6, tag = 0xF9
 *    0xE000E..0xE0041: Interleaved "Copr.(c)Tek, Inc., 1988,89" (both ROMs)
 *    0xE0044..0xE005F: 0xFF padding (28 bytes)
 * ============================================================================ */
const uint8_t dsy_rom_header[96] = {
    0x15, 0x1F, 0x39, 0xE6, 0x55, 0x55, 0x03, 0x02, 0x00, 0x00, 0xFF, 0xFF, 0xF8, 0xF9, 0x43, 0x43,
    0x6F, 0x6F, 0x70, 0x70, 0x72, 0x72, 0x2E, 0x2E, 0x28, 0x28, 0x63, 0x63, 0x29, 0x29, 0x54, 0x54,
    0x65, 0x65, 0x6B, 0x6B, 0x2C, 0x2C, 0x20, 0x20, 0x49, 0x49, 0x6E, 0x6E, 0x63, 0x63, 0x2E, 0x2E,
    0x2C, 0x2C, 0x20, 0x20, 0x31, 0x31, 0x39, 0x39, 0x38, 0x38, 0x38, 0x38, 0x2C, 0x2C, 0x38, 0x38,
    0x39, 0x39, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

/* ============================================================================
 * 2. CS=0xEAAF Graphics & Font Data Segment (0xEAAF0..0xECD3F, 8,784 bytes)
 * ============================================================================ */

/* EAAF:0000 (0xEAAF0..0xEAAFF) — Video plane far pointers (NULL, NULL, BP2 5000:0000, BP1 6000:0000) */
const uint32_t eaaf_video_plane_ptrs[4] = {
    0x00000000UL, /* 0000:0000 */
    0x00000000UL, /* 0000:0000 */
    0x50000000UL, /* 5000:0000 */
    0x60000000UL /* 6000:0000 */
};

/* EAAF:0010 (0xEAB00..0xEAB1F) — Graticule & full-screen bounding rectangles */
const int16_t eaaf_graticule_rects[4][4] = {
    {   40,  144,  552,  656 },
    {   40,  144,  552,  400 },
    {   40,  432,  552,  688 },
    {    0,    0,  552,  704 }
};

/* EAAF:0030 (0xEAB20..0xEAB4F) — Bitmask lookup table (48 bytes) */
const uint8_t eaaf_bitmask_table[48] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
    0xFF, 0x1F, 0x00, 0x00, 0xFF, 0x7F, 0x00, 0x00, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0x01,
    0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x3F, 0x00, 0x00
};

/* EAAF:0060 (0xEAB50..0xEB92F) — UI Icon Bitmaps, Stipple Patterns & Pointer Tables (3,552 bytes) */
/* Sample EAAF:0060 (diamond icon): 0x0000, 0x0008, 0x001C, 0x003E, 0x001C, 0x0008, 0x0000 */
#define EAAF_ICONS_AND_TABLES_BASE  0xEAB50UL
#define EAAF_ICONS_AND_TABLES_SIZE  3552U
const uint16_t eaaf_sample_diamond_icon[7] = {
    0x0000, 0x0008, 0x001C, 0x003E, 0x001C, 0x0008, 0x0000
};

/* EAAF:0E40 (0xEB930..0xECD3F) — 10x16-bit (20 bytes/glyph) ASCII & Symbol Font (5,136 bytes = 256 glyphs + 16 B) */
/* Used by both RAMless POST (boot_ffc0.asm) and runtime text renderer (E7C8:000C / EA04:0000). */
#define EAAF_FONT_BASE_ADDR         0xEB930UL
#define EAAF_FONT_BYTES_PER_GLYPH   20U
#define EAAF_FONT_TOTAL_BYTES       5136U
const uint16_t eaaf_font_glyph_A[10] = { /* ASCII 'A' (0x41) @ 0xEB930 + 0x41*20 = 0xEBE44 */
    0x0000, 0x0000, 0x0FF8, 0x1080, 0x2080, 0x2080, 0x2080, 0x1080, 0x0FF8, 0x0000
};

/* ============================================================================
 * 3. Diagnostic Test Name String Pool (0xED444..0xED7AF, 876 bytes)
 * ============================================================================ */
const char * const diag_test_name_strings[57] = {
    "ROM Location", /* 0xED450 */
    "ROM Checksum", /* 0xED462 */
    "Static RAM  ", /* 0xED474 */
    "Timers      ", /* 0xED486 */
    "DMAs        ", /* 0xED498 */
    "Exec Intrfce", /* 0xED4AA */
    "Timing      ", /* 0xED4BC */
    "Address Mux ", /* 0xED4CE */
    "Bit Plane 1 ", /* 0xED4E0 */
    "Bit Plane 2 ", /* 0xED4F2 */
    "Trace Plane ", /* 0xED504 */
    "VRS Gen     ", /* 0xED516 */
    "CRT Driver  ", /* 0xED528 */
    "Dsy Control ", /* 0xED53A */
    "Video Gen   ", /* 0xED54B */
    "U612        ", /* 0xED55C */
    "U602        ", /* 0xED56A */
    "U612        ", /* 0xED578 */
    "U602        ", /* 0xED586 */
    "Data Lines  ", /* 0xED594 */
    "Address/Data", /* 0xED5A2 */
    "Timer 0     ", /* 0xED5B0 */
    "Timer 1     ", /* 0xED5BE */
    "Timer 2     ", /* 0xED5CC */
    "DMA 0       ", /* 0xED5DA */
    "DMA 1       ", /* 0xED5E8 */
    "Command Port", /* 0xED5F6 */
    "DMA Access  ", /* 0xED604 */
    "Wavefrm Port", /* 0xED612 */
    "Attributes  ", /* 0xED620 */
    "Trace CAS   ", /* 0xED62E */
    "BSRLOAD     ", /* 0xED63C */
    "Bit1 CAS    ", /* 0xED64A */
    "ACCLK       ", /* 0xED658 */
    "Trace RAS   ", /* 0xED666 */
    "CRTC R/W    ", /* 0xED674 */
    "B2HE        ", /* 0xED682 */
    "B1LE        ", /* 0xED690 */
    "V0LE        ", /* 0xED69E */
    "Crastersync ", /* 0xED6AC */
    "Cfieldsync  ", /* 0xED6BA */
    "Dispen      ", /* 0xED6C8 */
    "MPU Address ", /* 0xED6D6 */
    "CRTC Address", /* 0xED6E4 */
    "CRTC R/W    ", /* 0xED6F2 */
    "Data Lines  ", /* 0xED700 */
    "Address/Data", /* 0xED70E */
    "Data Lines  ", /* 0xED71C */
    "Address/Data", /* 0xED72A */
    "Data Lines  ", /* 0xED738 */
    "Address/Data", /* 0xED746 */
    "Single Axis ", /* 0xED754 */
    "Dual Axis   ", /* 0xED762 */
    "Color Map   ", /* 0xED770 */
    "Video Shfter", /* 0xED77E */
    "Priority    ", /* 0xED78C */
    "Stimulus    " /* 0xED79A */
};

/* ============================================================================
 * 4. Easter Egg Contributor Credits Pool (0xED88E..0xEF15F, 6,354 bytes)
 *    Rendered by dsy_show_credits() @ ED7B:0000 via SM_OP_SCROLL_TEXT (0x11):
 *      - 77 lines @ 0xED88E (49 bytes/line): Full Tektronix 11801 contributor list
 *      - 25 lines @ 0xEE74C (49 bytes/line): Display Subsystem team (selector == 0x35)
 * ============================================================================ */
const char dsy_credits_full[77][49] = {
    "    The following is a list of many of the      ",
    "individuals who contributed to the success      ",
    "of this product.                                ",
    "                                                ",
    "                                                ",
    "Agoston Agoston         Randy Ainslie           ",
    "Mark Anderson           Gene Andrews            ",
    "Ron Archer              Fred Armentrout         ",
    "Dave Armstrong          Sonya Babbitt           ",
    "Chris Bartell           Brian Batson            ",
    "Garve Beckham           Tim Bennington-Davis    ",
    "Bill Berg               Butch Berquist          ",
    "Ray Blohm               John Boatwright         ",
    "Betty Bonham            Linda Boylen            ",
    "Jay Bruce               Greg Brunswick          ",
    "Ray Capelli             John Carlson            ",
    "Jim Carter              Bob Chandler            ",
    "Peter Chao              Hilde Cochran           ",
    "Brian Colony            Darrell Courtney        ",
    "Lew Cummings            Doni Danner             ",
    "Chuck Davis             Rob DeVoe               ",
    "Brian Diehm             Laszlo Dobos            ",
    "Chuck Duquette          Tom Dye                 ",
    "John Eskeldson          Brad Figg               ",
    "Diana Fisher            Gary Fladstol           ",
    "Gerry Foard             Pam Fodrea              ",
    "Chris Gadke             Jim Geddes              ",
    "Dean Gehnert            Ted Gerlinger           ",
    "Lorna Goedel            John Gothie             ",
    "Carolyn Gray            Dick Griffin            ",
    "Dick Guarnero           Mia Guthrie             ",
    "Scott Halsted           Kathy Hargis            ",
    "Ron Harm                Daniel Harris           ",
    "Dolly Hart              Shirley Hart            ",
    "Kim Hastings            Mitch Hawkey            ",
    "John Hazard             Frank Hermance          ",
    "Lisa Herring            Mark Hinrichs           ",
    "Ken Holland             Alan Hooton             ",
    "Donna Huber             Ivan Jackson            ",
    "Polly Jennings          Paulette Jesse          ",
    "Murlan Kaufman          Stan Kaveckis           ",
    "Diane Kemper            Dean Kidd               ",
    "Cam Kines               Karen King              ",
    "Derr Kleintob           Bev Kramlich            ",
    "Dennis Kucera           Roy Lewallen            ",
    "Paulyne Lewis           Ken Longgrear           ",
    "Chris Lord              Jon Lueker              ",
    "Krystn McCaleb          Bill McConnell          ",
    "Stu McNaughton          Jake Mintz              ",
    "Clark Morgan            Jerry Nelson            ",
    "Reba Norris             Howard Nutt             ",
    "Mike O'Shanecy          Steve Pepper            ",
    "Barbara Ports           David Powe              ",
    "V. Prasannan            Duane Proefrock         ",
    "John Rettig             Susan Reynolds          ",
    "Nader Rezvani           Greg Rogers             ",
    "Tom Rousseau            Doug Rowe               ",
    "Mark Rust               Lois Sanders            ",
    "Bill Schell             Monika Schlesser        ",
    "Bob Schmitt             Chuck Scott             ",
    "Al Seaman               Mehrab Sedeh            ",
    "Terry Sherbeck          Linda Slusher           ",
    "Lou Sowa                Jim Stanley             ",
    "Gil Stephens            Jerry Sternes           ",
    "Don Stewart             Sam Strang              ",
    "Carolyn Strong          Wally Sutton            ",
    "Mahmood Tahanpesar      Jim Tallman             ",
    "Dan Taylor              Erik Teose              ",
    "Paul Thompson           Mark Tilden             ",
    "Jan Todd                Frank Tucker            ",
    "Rod VanLoon             Harold Vandecoevering   ",
    "Paul Vankat             Matt Vogt               ",
    "Nate Whitmore           Pat Wieber              ",
    "Wayne Wilburn           Pat Wiley               ",
    "Tom Wilson              Ray Zandonatti          ",
    "Carol Zlab                                      ",
    "                                                "
};

const char dsy_credits_dsy_team[25][49] = {
    "    This product was made possible through      ",
    "the dedicated efforts of many individuals,      ",
    "the following of which comprised the design     ",
    "team.                                           ",
    "                                                ",
    "                                                ",
    "Fred Armentrout         Chris Bartell           ",
    "Butch Berquist          John Boatwright         ",
    "Betty Bonham            Greg Brunswick          ",
    "Peter Chao              Rob DeVoe               ",
    "Laszlo Dobos            Tom Dye                 ",
    "Brad Figg               Diana Fisher            ",
    "Jim Geddes              Dean Gehnert            ",
    "Kim Hastings            Mitch Hawkey            ",
    "Alan Hooton             Polly Jennings          ",
    "Murlan Kaufman          Bev Kramlich            ",
    "Stu McNaughton          Clark Morgan            ",
    "Jerry Nelson            Mike O'Shanecy          ",
    "Barbara Ports           V. Prasannan            ",
    "Terry Sherbeck          Jim Stanley             ",
    "Don Stewart             Mahmood Tahanpesar      ",
    "Jim Tallman             Dan Taylor              ",
    "Erik Teose              Mark Tilden             ",
    "Harold Vandecoevering                           ",
    "                                                "
};

/* ============================================================================
 * 5. Diagnostic Error, FRU & Kernel POST String Pools
 * ============================================================================ */
/* 0xEF6D0..0xEF7EF (288 bytes) */
const char * const diag_error_strings[11] = {
    "Invalid comm test cmd   ", /* 0xEF6D0 */
    "Invalid self  test cmd  ", /* 0xEF6E9 */
    "Illegal self  test cmd  ", /* 0xEF702 */
    "Out of order self cmd   ", /* 0xEF71B */
    "Illegal extended msg    ", /* 0xEF734 */
    "Invalid extended msg    ", /* 0xEF74D */
    "Illegal screen msg      ", /* 0xEF766 */
    "No exec halt cmd        ", /* 0xEF77F */
    "Illegal diag rtn mode   ", /* 0xEF798 */
    "Invalid ack msg         ", /* 0xEF7B1 */
    "Illegal time trapped cmd" /* 0xEF7CA */
};

/* 0xF0224..0xF028F (108 bytes) */
const char * const diag_fru_strings[5] = {
    "Display Controller Board", /* 0xF0224 */
    "Compressor Board", /* 0xF023D */
    "CRT Driver Board", /* 0xF024E */
    "Cathode Ray Tube (CRT)", /* 0xF025F */
    "Firmware Kit" /* 0xF0276 */
};

/* 0xF08E5..0xF0B0F (555 bytes) */
const char * const post_kernel_names[19] = {
    "   Dsy Kernel Failure   ", /* 0xF0930 */
    "      RAM Data Line     ", /* 0xF0949 */
    "                        ", /* 0xF0962 */
    " Diagnostics in Progress", /* 0xF097B */
    "   Dsy Kernel Failure   ", /* 0xF0994 */
    "      RAM Data Bit      ", /* 0xF09AD */
    "   Dsy Kernel Failure   ", /* 0xF09C6 */
    "   U612 ROM Location    ", /* 0xF09E0 */
    "   U602 ROM Location    ", /* 0xF09F9 */
    "   U612 ROM Checksum    ", /* 0xF0A12 */
    "   U602 ROM Checksum    ", /* 0xF0A2B */
    "        DMA 0           ", /* 0xF0A44 */
    "        DMA 1           ", /* 0xF0A5D */
    "       Timer 0          ", /* 0xF0A76 */
    "       Timer 1          ", /* 0xF0A8F */
    "       Timer 2          ", /* 0xF0AA8 */
    "   Exec Communication   ", /* 0xF0AC2 */
    " Self Test in Progress  ", /* 0xF0ADC */
    " Comm Test in Progress  " /* 0xF0AF6 */
};
