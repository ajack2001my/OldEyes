#include <pebble.h>
/* AppMessage uses RAW NUMERIC key IDs. CloudPebble's toolchain never emits
 * the message-key table (build log: "message_key_header: -> ..." has no
 * sources), so symbolic-keyed fields are dropped by the phone at send time
 * ("k: empty"). The JS companion therefore sends {10000: sunrise, 10001:
 * sunset, 10002: 'T:'+temp, 10003: 'D:'+desc, 10004: 'L:'+place, 10005:
 * 'A:'+aqi}; these IDs map to package.json messageKeys starting at 10000.
 * dict_find() on those IDs is the primary path
 * (order-independent); the marker/value scan and the "k:" diag dump in
 * prv_app_message_handler are kept as fallback + diagnostic (the watch has
 * no shell access). */
/* Hardcoded tick locations per screen below (the upload toolchain drops
 * separate .h files, so the tables are inlined). All 60 ticks are at 6-degree
 * intervals, start on the screen edge and point toward the screen centre.
 * Every fifth tick is the longer 5-minute mark. On rectangular screens only,
 * pull each long tick's inner tip 1 px toward the rim; round ticks are unchanged.
 * Platforms: 144x168 (aplite/basalt/diorite/flint), 200x228 (emery), 180 round
 * (chalk), 260 round (gabbro). */
/* Tick table format. Every 60-entry table below encodes one tick mark as a
 * line from (x1,y1) to (x2,y2). The base (x1,y1) sits on the screen boundary;
 * the tip (x2,y2) is on the same ray toward the screen centre. Entries run in
 * minute order starting at 12 o'clock clockwise; minutes divisible by 5 are
 * the long ticks. Integer coordinates are rounded to the nearest pixel. */
typedef struct { int16_t x1; int16_t y1; int16_t x2; int16_t y2; } TickLoc;
#define TICK_COUNT 60
#if PBL_DISPLAY_WIDTH == 144
/* aplite/basalt/diorite/flint 144x168 - 60 ticks */
#define LINE_T 4
static const TickLoc TICKS[TICK_COUNT] = {
    { 72, 0, 72, 14 },
    { 81, 0, 80, 9 },
    { 90, 0, 88, 9 },
    { 99, 0, 97, 9 },
    { 109, 0, 106, 8 },
    { 120, 0, 113, 12 },
    { 133, 0, 128, 7 },
    { 143, 5, 137, 12 },
    { 143, 20, 136, 26 },
    { 143, 32, 136, 38 },
    { 143, 43, 131, 50 },
    { 143, 52, 135, 56 },
    { 143, 61, 134, 64 },
    { 143, 69, 134, 71 },
    { 143, 77, 134, 77 },
    { 143, 84, 129, 84 },
    { 143, 91, 134, 91 },
    { 143, 99, 134, 97 },
    { 143, 107, 134, 104 },
    { 143, 116, 135, 112 },
    { 143, 125, 131, 118 },
    { 143, 136, 136, 130 },
    { 143, 148, 136, 142 },
    { 143, 163, 137, 156 },
    { 132, 167, 127, 160 },
    { 120, 167, 113, 155 },
    { 109, 167, 105, 159 },
    { 99, 167, 96, 158 },
    { 90, 167, 88, 158 },
    { 81, 167, 80, 158 },
    { 72, 167, 72, 153 },
    { 63, 167, 64, 158 },
    { 54, 167, 56, 158 },
    { 45, 167, 48, 158 },
    { 35, 167, 39, 159 },
    { 24, 167, 31, 155 },
    { 12, 167, 17, 160 },
    { 0, 164, 6, 157 },
    { 0, 149, 7, 143 },
    { 0, 136, 7, 131 },
    { 0, 126, 12, 119 },
    { 0, 116, 8, 112 },
    { 0, 107, 9, 105 },
    { 0, 99, 9, 97 },
    { 0, 92, 9, 91 },
    { 0, 84, 14, 84 },
    { 0, 76, 9, 77 },
    { 0, 69, 9, 71 },
    { 0, 61, 9, 63 },
    { 0, 52, 8, 56 },
    { 0, 42, 12, 49 },
    { 0, 32, 7, 37 },
    { 0, 19, 7, 25 },
    { 0, 4, 6, 11 },
    { 11, 0, 16, 7 },
    { 24, 0, 31, 12 },
    { 35, 0, 38, 8 },
    { 45, 0, 47, 9 },
    { 54, 0, 56, 9 },
    { 63, 0, 64, 9 }
};
#elif PBL_DISPLAY_WIDTH == 200
/* emery   200x228 rect - 60 ticks */
#define LINE_T 5
static const TickLoc TICKS[TICK_COUNT] = {
    { 100, 0, 100, 19 },
    { 112, 0, 111, 12 },
    { 124, 0, 122, 12 },
    { 137, 0, 133, 11 },
    { 151, 0, 146, 11 },
    { 166, 0, 157, 16 },
    { 183, 0, 176, 10 },
    { 199, 4, 191, 13 },
    { 199, 25, 190, 33 },
    { 199, 42, 189, 49 },
    { 199, 57, 183, 66 },
    { 199, 70, 188, 75 },
    { 199, 82, 188, 86 },
    { 199, 93, 187, 95 },
    { 199, 104, 187, 105 },
    { 199, 114, 180, 114 },
    { 199, 124, 187, 123 },
    { 199, 135, 187, 133 },
    { 199, 146, 188, 142 },
    { 199, 158, 188, 153 },
    { 199, 171, 183, 162 },
    { 199, 186, 189, 179 },
    { 199, 203, 190, 195 },
    { 199, 224, 191, 215 },
    { 182, 227, 175, 217 },
    { 165, 227, 156, 211 },
    { 150, 227, 145, 216 },
    { 137, 227, 133, 216 },
    { 124, 227, 122, 215 },
    { 112, 227, 111, 215 },
    { 100, 227, 100, 208 },
    { 88, 227, 89, 215 },
    { 76, 227, 78, 215 },
    { 63, 227, 67, 216 },
    { 50, 227, 55, 216 },
    { 35, 227, 44, 211 },
    { 18, 227, 25, 217 },
    { 0, 225, 8, 216 },
    { 0, 204, 9, 196 },
    { 0, 187, 10, 180 },
    { 0, 172, 16, 163 },
    { 0, 159, 11, 154 },
    { 0, 146, 11, 143 },
    { 0, 135, 12, 133 },
    { 0, 125, 12, 123 },
    { 0, 114, 19, 114 },
    { 0, 103, 12, 105 },
    { 0, 93, 12, 95 },
    { 0, 82, 11, 85 },
    { 0, 69, 11, 74 },
    { 0, 56, 16, 65 },
    { 0, 41, 10, 48 },
    { 0, 24, 9, 32 },
    { 0, 3, 8, 12 },
    { 17, 0, 24, 10 },
    { 34, 0, 43, 16 },
    { 49, 0, 54, 11 },
    { 63, 0, 67, 11 },
    { 76, 0, 78, 12 },
    { 88, 0, 89, 12 }
};
#elif PBL_DISPLAY_WIDTH == 180
/* chalk   180x180 round - 60 ticks */
#define LINE_T 6
static const TickLoc TICKS[TICK_COUNT] = {
    { 90, 0, 90, 20 },
    { 99, 0, 98, 12 },
    { 109, 2, 106, 14 },
    { 118, 4, 114, 16 },
    { 127, 8, 122, 19 },
    { 135, 12, 125, 29 },
    { 143, 17, 136, 27 },
    { 150, 23, 142, 32 },
    { 157, 30, 148, 38 },
    { 163, 37, 153, 44 },
    { 168, 45, 151, 55 },
    { 172, 53, 161, 58 },
    { 176, 62, 164, 66 },
    { 178, 71, 166, 74 },
    { 179, 81, 168, 82 },
    { 179, 90, 160, 90 },
    { 179, 99, 168, 98 },
    { 178, 109, 166, 106 },
    { 176, 118, 164, 114 },
    { 172, 127, 161, 122 },
    { 168, 135, 151, 125 },
    { 163, 143, 153, 136 },
    { 157, 150, 148, 142 },
    { 150, 157, 142, 148 },
    { 143, 163, 136, 153 },
    { 135, 168, 125, 151 },
    { 127, 172, 122, 161 },
    { 118, 176, 114, 164 },
    { 109, 178, 106, 166 },
    { 99, 179, 98, 168 },
    { 90, 179, 90, 160 },
    { 81, 179, 82, 168 },
    { 71, 178, 74, 166 },
    { 62, 176, 66, 164 },
    { 53, 172, 58, 161 },
    { 45, 168, 55, 151 },
    { 37, 163, 44, 153 },
    { 30, 157, 38, 148 },
    { 23, 150, 32, 142 },
    { 17, 143, 27, 136 },
    { 12, 135, 29, 125 },
    { 8, 127, 19, 122 },
    { 4, 118, 16, 114 },
    { 2, 109, 14, 106 },
    { 0, 99, 12, 98 },
    { 0, 90, 20, 90 },
    { 0, 81, 12, 82 },
    { 2, 71, 14, 74 },
    { 4, 62, 16, 66 },
    { 8, 53, 19, 58 },
    { 12, 45, 29, 55 },
    { 17, 37, 27, 44 },
    { 23, 30, 32, 38 },
    { 30, 23, 38, 32 },
    { 37, 17, 44, 27 },
    { 45, 12, 55, 29 },
    { 53, 8, 58, 19 },
    { 62, 4, 66, 16 },
    { 71, 2, 74, 14 },
    { 81, 0, 82, 12 }
};
#elif PBL_DISPLAY_WIDTH == 260
/* gabbro  260x260 round - 60 ticks */
#define LINE_T 7
static const TickLoc TICKS[TICK_COUNT] = {
    { 130, 0, 130, 25 },
    { 144, 1, 142, 16 },
    { 157, 3, 154, 18 },
    { 170, 6, 166, 21 },
    { 183, 11, 177, 25 },
    { 195, 17, 183, 39 },
    { 206, 25, 198, 37 },
    { 217, 33, 207, 45 },
    { 227, 43, 215, 53 },
    { 235, 54, 223, 62 },
    { 243, 65, 221, 77 },
    { 249, 77, 235, 83 },
    { 254, 90, 239, 94 },
    { 257, 103, 242, 106 },
    { 259, 116, 244, 118 },
    { 259, 130, 235, 130 },
    { 259, 144, 244, 142 },
    { 257, 157, 242, 154 },
    { 254, 170, 239, 166 },
    { 249, 183, 235, 177 },
    { 243, 195, 221, 182 },
    { 235, 206, 223, 198 },
    { 227, 217, 215, 207 },
    { 217, 227, 207, 215 },
    { 206, 235, 198, 223 },
    { 195, 243, 183, 221 },
    { 183, 249, 177, 235 },
    { 170, 254, 166, 239 },
    { 157, 257, 154, 242 },
    { 144, 259, 142, 244 },
    { 130, 259, 130, 235 },
    { 116, 259, 118, 244 },
    { 103, 257, 106, 242 },
    { 90, 254, 94, 239 },
    { 77, 249, 83, 235 },
    { 65, 243, 77, 221 },
    { 54, 235, 62, 223 },
    { 43, 227, 53, 215 },
    { 33, 217, 45, 207 },
    { 25, 206, 37, 198 },
    { 17, 195, 39, 183 },
    { 11, 183, 25, 177 },
    { 6, 170, 21, 166 },
    { 3, 157, 18, 154 },
    { 1, 144, 16, 142 },
    { 0, 130, 25, 130 },
    { 1, 116, 16, 118 },
    { 3, 103, 18, 106 },
    { 6, 90, 21, 94 },
    { 11, 77, 25, 83 },
    { 17, 65, 39, 77 },
    { 25, 54, 37, 62 },
    { 33, 43, 45, 53 },
    { 43, 33, 53, 45 },
    { 54, 25, 62, 37 },
    { 65, 17, 77, 39 },
    { 77, 11, 83, 25 },
    { 90, 6, 94, 21 },
    { 103, 3, 106, 18 },
    { 116, 1, 118, 16 }
};
#else
#error "OldEyes: unsupported display resolution"
#endif


/* Layout and fonts are selected per display size. Rectangles use a top hour
 * region and bottom date/steps region; rounds use the upper half for the hour
 * and stack date/steps in the lower half. Overlay row positions are measured
 * dynamically so long place names can wrap; fonts, band, gaps and raise remain
 * platform-specific. */
#define SCR_W PBL_DISPLAY_WIDTH
#define SCR_H PBL_DISPLAY_HEIGHT

#if PBL_DISPLAY_WIDTH == 144
  /* aplite/basalt/diorite/flint 144x168; date/steps anchors are 1/27. */
  #define HOURS_FONT        FONT_KEY_ROBOTO_BOLD_SUBSET_49
  #define OVERLAY_TEMP_FONT FONT_KEY_BITHAM_42_BOLD
  #define DATE_FONT         FONT_KEY_GOTHIC_28_BOLD
  #define OVERLAY_TEXT_FONT FONT_KEY_GOTHIC_24_BOLD
  #define ROUND_DATE_FONT   FONT_KEY_GOTHIC_24_BOLD
  #define TOP_REGION_H      112
  #define BOTTOM_REGION_Y   112
  #define BOTTOM_REGION_H   56
  #define HOURS_BOX_W       129
  #define HOURS_BOX_X       7
  #define HOURS_BOX_Y       3
  #define DATE_CENTER_OFF   1
  #define STEPS_CENTER_OFF  26
  #define OVERLAY_TEMP_Y    3
  #define OVERLAY_GAP       3
  #define OVERLAY_GAP_DA    0
  #define OVERLAY_ROW_RAISE 8
  #define TEMP_BAND_H       50
  #define BATTERY_TOP           9
  #define BATTERY_RIGHT_INSET   11
#elif PBL_DISPLAY_WIDTH == 200
  /* emery 200x228. */
  #define HOURS_FONT        FONT_KEY_ROBOTO_BOLD_SUBSET_49
  #define OVERLAY_TEMP_FONT FONT_KEY_BITHAM_42_BOLD
  #define DATE_FONT         FONT_KEY_GOTHIC_24_BOLD
  #define OVERLAY_TEXT_FONT FONT_KEY_GOTHIC_24_BOLD
  #define ROUND_DATE_FONT   FONT_KEY_GOTHIC_24_BOLD
  #define TOP_REGION_H      152
  #define BOTTOM_REGION_Y   152
  #define BOTTOM_REGION_H   76
  #define HOURS_BOX_W       180
  #define HOURS_BOX_X       10
  #define HOURS_BOX_Y       3
  #define DATE_CENTER_OFF   14
  #define STEPS_CENTER_OFF  42
  #define OVERLAY_TEMP_Y    3
  #define OVERLAY_GAP       3
  #define OVERLAY_GAP_DA    0
  #define OVERLAY_ROW_RAISE 8
  #define TEMP_BAND_H       68
  #define BATTERY_TOP           12
  #define BATTERY_RIGHT_INSET   14
#elif PBL_DISPLAY_WIDTH == 180
  /* chalk 180x180 round. */
  #define HOURS_FONT        FONT_KEY_ROBOTO_BOLD_SUBSET_49
  #define OVERLAY_TEMP_FONT FONT_KEY_BITHAM_42_BOLD
  #define DATE_FONT         FONT_KEY_GOTHIC_24_BOLD
  #define OVERLAY_TEXT_FONT FONT_KEY_GOTHIC_18_BOLD
  #define ROUND_DATE_FONT   FONT_KEY_GOTHIC_18_BOLD
  #define TOP_REGION_H      120
  #define BOTTOM_REGION_Y   120
  #define BOTTOM_REGION_H   60
  #define HOURS_BOX_W       162
  #define HOURS_BOX_X       9
  #define HOURS_BOX_Y       3
  #define ROUND_DATE_RAISE  1
  #define DATE_CENTER_OFF   12
  #define STEPS_CENTER_OFF  33
  #define OVERLAY_TEMP_Y    3
  #define OVERLAY_GAP       3
  #define OVERLAY_GAP_DA    0
  #define OVERLAY_ROW_RAISE 8
  #define TEMP_BAND_H       54
  #define BATTERY_RIGHT_INSET   14
#elif PBL_DISPLAY_WIDTH == 260
  /* gabbro 260x260 round. */
  #define HOURS_FONT        FONT_KEY_ROBOTO_BOLD_SUBSET_49
  #define OVERLAY_TEMP_FONT FONT_KEY_BITHAM_42_BOLD
  #define DATE_FONT         FONT_KEY_GOTHIC_28_BOLD
  #define OVERLAY_TEXT_FONT FONT_KEY_GOTHIC_28_BOLD
  #define ROUND_DATE_FONT   FONT_KEY_GOTHIC_28_BOLD
  #define TOP_REGION_H      173
  #define BOTTOM_REGION_Y   173
  #define BOTTOM_REGION_H   87
  #define HOURS_BOX_W       234
  #define HOURS_BOX_X       13
  #define HOURS_BOX_Y       3
  #define ROUND_DATE_RAISE  1
  #define DATE_CENTER_OFF   18
  #define STEPS_CENTER_OFF  52
  #define OVERLAY_TEMP_Y    3
  #define OVERLAY_GAP       3
  #define OVERLAY_GAP_DA    0
  #define OVERLAY_ROW_RAISE 8
  #define TEMP_BAND_H       78
  #define BATTERY_RIGHT_INSET   18
#else
  #error "OldEyes: unsupported display resolution"
#endif

/* ---- Shared state -------------------------------------------------------
 * Overlay timers implement the shake sequence: by day it shows immediately,
 * at night 2 s after the tap ((ii)); the hide timer keeps it up 5 s.
 * s_messages_received / s_messages_dropped feed the overlay
 * diagnostics; s_sunrise / s_sunset drive day/night colour; s_weather_temp,
 * s_weather_desc, s_aqi and s_place_name hold the last values received from
 * the phone; s_diag accumulates the "k:" tuple dump drawn on the no-weather
 * overlay. */
static Window *s_window;
static Layer *s_canvas;
static AppTimer *s_overlay_show_timer;
static AppTimer *s_overlay_hide_timer;
static bool s_overlay_active;
static uint32_t s_messages_received;
static uint32_t s_messages_dropped;

/* Redraw suppression: while the user is inside their scheduled quiet-time
 * window (likely asleep) or the watch sits on the charger (off-wrist), skip
 * periodic repaints; the face is only repainted once the displayed
 * minute/hour would go stale. s_is_plugged is pushed by the battery handler;
 * quiet_time_is_active() is a free call - no extra sensor is used. */
static bool s_is_plugged;
static int s_last_drawn_hour = -1;
static int s_last_drawn_min = -1;

static time_t s_sunrise;
static time_t s_sunset;
static char s_weather_temp[16];
static char s_weather_desc[32];
static char s_place_name[48];
static char s_aqi[32];
static char s_diag[128];

static const char *const MONTHS[] = {
  "Jan", "Feb", "Mar", "Apr", "May", "Jun",
  "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

/* Night (inverted colours) from sunset until sunrise. Until the phone has
 * delivered sunrise/sunset times, use a local-time fallback: NIGHT 19:00-06:59,
 * DAY 07:00-18:59. */
static bool prv_is_night(time_t now) {
  if (s_sunrise == 0 || s_sunset == 0) {
    struct tm *local_now = localtime(&now);
    if (!local_now) {
      return true;
    }
    return local_now->tm_hour >= 19 || local_now->tm_hour < 7;
  }
  return (now < s_sunrise) || (now >= s_sunset);
}

/* True while the face should not be repainted: the user's quiet-time window
 * (likely asleep) or the watch sitting on the charger (off-wrist). Both
 * signals are free (quiet_time_is_active() + the battery service), so this
 * costs no sensor power; it only skips the blit. */
static bool prv_redraw_suppressed(void) {
  return quiet_time_is_active() || s_is_plugged;
}

/* Draw text centred horizontally AND vertically inside `box`. The Pebble
 * text API only centres one way at a time, so the rendered content size is
 * measured first and the box is nudged vertically to compensate. */
static void prv_draw_text_centered(GContext *ctx, const char *text, GFont font,
                                   GRect box, GColor ink) {
  if (!text || !text[0]) {
    return;
  }
  GSize sz = graphics_text_layout_get_content_size(text, font, box,
                                                   GTextOverflowModeWordWrap,
                                                   GTextAlignmentCenter);
  GRect r = GRect(box.origin.x,
                  box.origin.y + (box.size.h - sz.h) / 2,
                  box.size.w,
                  sz.h);
  graphics_context_set_text_color(ctx, ink);
  graphics_draw_text(ctx, text, font, r, GTextOverflowModeWordWrap,
                     GTextAlignmentCenter, NULL);
}

/* Text drawn top-anchored in a row of known height `h`, centred horizontally.
 * Unlike prv_draw_text_centered this does NOT vertical-centre, so rows can be
 * packed with exact gaps between them (the round overlay layout). */
static void prv_draw_text_hcentered(GContext *ctx, const char *text, GFont font,
                                    int16_t y, int16_t h, GColor ink) {
  if (!text || !text[0]) {
    return;
  }
  graphics_context_set_text_color(ctx, ink);
  graphics_draw_text(ctx, text, font, GRect(0, y, SCR_W, h),
                     GTextOverflowModeWordWrap, GTextAlignmentCenter, NULL);
}

/* The minute progress line (minute 0 = nothing). It starts at 12 o'clock and
 * ends at the matching minute tick, advancing 1/60 of a full turn per minute.
 * At minute 59 it stops at the 59-minute tick, leaving the final 6-degree gap
 * to 12 o'clock. Round screens draw a swept circle arc; rectangular screens
 * walk the five polyline segments around the edge and place each endpoint at
 * that tick's position. On rectangles, `c` positions the stroke so its outer
 * edge meets the display border. */
static void prv_draw_minute_line(GContext *ctx, int32_t minute) {
  if (minute <= 0) {
    return;
  }

#if defined(PBL_ROUND)
  /* Round screens: an arc around the circular edge. */
  const int16_t center = SCR_W / 2;
  const int16_t radius = (SCR_W / 2) - (LINE_T / 2);
  graphics_context_set_stroke_width(ctx, LINE_T);
  const int32_t sweep = (int32_t)(((int64_t)minute * TRIG_MAX_ANGLE) / 60);
  GRect arc_box = GRect(center - radius, center - radius, radius * 2, radius * 2);
  /* Pebble's arc angle 0 is 12 o'clock; angles increase clockwise. */
  graphics_draw_arc(ctx, arc_box, GOvalScaleModeFitCircle, 0, sweep);
#else
  /* Rectangular screens: keep the outer stroke edge on the display border. */
  const int8_t c = LINE_T / 2;
  const int16_t w = SCR_W - 1 - c;
  const int16_t h = SCR_H - 1 - c;

  GPoint corners[5];
  corners[0] = GPoint(w, c);             /* top-right */
  corners[1] = GPoint(w, h);             /* bottom-right */
  corners[2] = GPoint(c, h);             /* bottom-left */
  corners[3] = GPoint(c, c);             /* top-left */
  corners[4] = GPoint(SCR_W / 2, c);     /* back to 12 o'clock */

  const int32_t seg_len[5] = {
    w - SCR_W / 2,
    h - c,
    w - c,
    h - c,
    SCR_W / 2 - c
  };
  const TickLoc tick = TICKS[minute];
  const int16_t tick_x = tick.x1;
  const int16_t tick_y = tick.y1;
  int32_t rem;

  /* Rectangular ticks are radial, so their spacing along the perimeter is
   * not uniform. Convert this minute's outer tick point to distance along the
   * inset border instead of dividing the perimeter into 60 equal pieces. */
  if (tick_y == 0) {
    if (tick_x >= SCR_W / 2) {
      rem = tick_x - SCR_W / 2;
    } else {
      const int16_t x = tick_x < c ? c : tick_x;
      rem = seg_len[0] + seg_len[1] + seg_len[2] + seg_len[3] +
            (x - c);
    }
  } else if (tick_x == SCR_W - 1) {
    int16_t y = tick_y < c ? c : tick_y;
    if (y > h) y = h;
    rem = seg_len[0] + (y - c);
  } else if (tick_y == SCR_H - 1) {
    int16_t x = tick_x < c ? c : tick_x;
    if (x > w) x = w;
    rem = seg_len[0] + seg_len[1] + (w - x);
  } else {
    int16_t y = tick_y < c ? c : tick_y;
    if (y > h) y = h;
    rem = seg_len[0] + seg_len[1] + seg_len[2] + (h - y);
  }

  GPoint pts[6];
  int n = 0;
  pts[n++] = GPoint(SCR_W / 2, c);

  for (int k = 0; k < 5 && rem > 0; k++) {
    if (rem >= seg_len[k]) {
      pts[n++] = corners[k];
      rem -= seg_len[k];
    } else {
      int32_t x = corners[k].x;
      int32_t y = corners[k].y;
      GPoint from = pts[n - 1];
      if (seg_len[k] > 0) {
        x = from.x + ((corners[k].x - from.x) * rem) / seg_len[k];
        y = from.y + ((corners[k].y - from.y) * rem) / seg_len[k];
      }
      pts[n++] = GPoint((int16_t)x, (int16_t)y);
      rem = 0;
    }
  }

  graphics_context_set_stroke_width(ctx, LINE_T);
  for (int qi = 1; qi < n; qi++) {
    graphics_draw_line(ctx, pts[qi - 1], pts[qi]);
  }
#endif
}

/* Battery indicator. Reads the charge state from
 * battery_state_service_peek(); while the charger is plugged in it shows
 * "CHRG", otherwise "<n>%" (no 100% special case). Rectangles place it in
 * the top-right corner (BATTERY_TOP / BATTERY_RIGHT_INSET); rounds keep the
 * battery at its previous absolute position while the date moves up 1 px.
 * Font is the platform's DATE_FONT / ROUND_DATE_FONT. `box` is a right-edge
 * area: the text is drawn
 * right-aligned so its right edge sits at SCR_W - BATTERY_RIGHT_INSET. */
static void prv_draw_battery(GContext *ctx, GRect box, GColor ink) {
  BatteryChargeState s = battery_state_service_peek();
  static char buf[8];
  if (s.is_plugged) {
    snprintf(buf, sizeof(buf), "CHRG");
  } else {
    snprintf(buf, sizeof(buf), "%d%%", s.charge_percent);
  }
  GFont font;
#if defined(PBL_ROUND)
  font = fonts_get_system_font(ROUND_DATE_FONT);
#else
  font = fonts_get_system_font(DATE_FONT);
#endif
  graphics_context_set_text_color(ctx, ink);
  graphics_draw_text(ctx, buf, font, box, GTextOverflowModeWordWrap,
                     GTextAlignmentRight, NULL);
}

/* The normal watchface: background fill, the 60 ticks, the minute progress
 * line, the hours text, then the date and steps lines in the bottom
 * region. Everything is recoloured per day/night via `bg`/`ink`. */
static void prv_draw_normal(GContext *ctx, struct tm *t) {
  const time_t now = time(NULL);
  const bool night = prv_is_night(now);
  const GColor bg = night ? GColorBlack : GColorWhite;
  const GColor ink = night ? GColorWhite : GColorBlack;

  graphics_context_set_fill_color(ctx, bg);
  graphics_fill_rect(ctx, GRect(0, 0, SCR_W, SCR_H), 0, GCornerNone);

  /* All 60 edge-to-centre ticks; every fifth is the longer 5-minute mark. */
  graphics_context_set_stroke_width(ctx, 2);
  graphics_context_set_stroke_color(ctx, ink);
  for (int i = 0; i < TICK_COUNT; i++) {
    graphics_draw_line(ctx,
                       GPoint(TICKS[i].x1, TICKS[i].y1),
                       GPoint(TICKS[i].x2, TICKS[i].y2));
  }

  /* minute progress line */
  graphics_context_set_stroke_width(ctx, LINE_T);
  graphics_context_set_stroke_color(ctx, ink);
  prv_draw_minute_line(ctx, t->tm_min);

  /* Hours: 24h, no leading zero, centred in the 75%-wide box. Round screens
   * center the text in a half-height box starting HOURS_BOX_Y px from the
   * top; rectangles use the full TOP_REGION_H box. */
  static char hour_buf[4];
  snprintf(hour_buf, sizeof(hour_buf), "%d", t->tm_hour);
#if defined(PBL_ROUND)
  GRect hours_box = GRect(HOURS_BOX_X, HOURS_BOX_Y, HOURS_BOX_W, SCR_H / 2);
#else
  GRect hours_box = GRect(HOURS_BOX_X, 0, HOURS_BOX_W, TOP_REGION_H);
#endif
  prv_draw_text_centered(ctx, hour_buf, fonts_get_system_font(HOURS_FONT),
                         hours_box, ink);

  static char date_buf[16];
  snprintf(date_buf, sizeof(date_buf), "%d-%s-%d",
           t->tm_mday, MONTHS[t->tm_mon], t->tm_year + 1900);

#if defined(PBL_ROUND)
  /* Round screens: date and steps live in the BOTTOM half. The date is
   * centred 25% down into it; the steps line is raised so its top edge sits
   * below the measured bottom edge of the date text. The date and steps are
   * raised by ROUND_DATE_RAISE; the battery stays at its prior absolute
   * position. */
  GRect measure = GRect(0, 0, SCR_W - 8, 2000);
  GFont round_font = fonts_get_system_font(ROUND_DATE_FONT);
  const int16_t half_h = SCR_H / 2;
  const int16_t date_c = half_h + half_h / 4 - ROUND_DATE_RAISE;
  const GSize date_sz = graphics_text_layout_get_content_size(
      date_buf, round_font, measure, GTextOverflowModeWordWrap,
      GTextAlignmentCenter);
  GRect date_box = GRect(0, date_c - half_h / 2, SCR_W, half_h);
  prv_draw_text_centered(ctx, date_buf, round_font, date_box, ink);
#if defined(PBL_HEALTH)
  static char steps_buf[16];
  snprintf(steps_buf, sizeof(steps_buf), "%lu steps",
           (unsigned long)health_service_sum_today(HealthMetricStepCount));
  const GSize steps_sz = graphics_text_layout_get_content_size(
      steps_buf, round_font, measure, GTextOverflowModeWordWrap,
      GTextAlignmentCenter);
  const int16_t steps_c = date_c + date_sz.h / 2 + 2 + steps_sz.h / 2;
  GRect steps_box = GRect(0, steps_c - half_h / 2, SCR_W, half_h);
  const int16_t date_text_top = date_box.origin.y +
      (date_box.size.h - date_sz.h) / 2;
  const int16_t steps_text_top = steps_box.origin.y +
      (steps_box.size.h - steps_sz.h) / 2;
  const int16_t date_text_bottom = date_text_top + date_sz.h;
  if (steps_text_top <= date_text_bottom) {
    steps_box.origin.y += date_text_bottom + 1 - steps_text_top;
  }
  prv_draw_text_centered(ctx, steps_buf, round_font, steps_box, ink);
#endif
  /* Keep the battery at its previous absolute position; the date and steps
   * have moved up 1 px. */
  const int16_t battery_bottom = date_c + ROUND_DATE_RAISE - date_sz.h / 2 - 3;
  GRect battery_box = GRect(0, battery_bottom - date_sz.h,
                            SCR_W - BATTERY_RIGHT_INSET, date_sz.h);
  prv_draw_battery(ctx, battery_box, ink);
#else
  /* Rectangle date and steps use their per-platform anchors. Measure both so
   * the raised steps line retains at least a 1 px gap from the date. */
  GFont date_font = fonts_get_system_font(DATE_FONT);
  GRect measure_box = GRect(0, 0, SCR_W, BOTTOM_REGION_H);
  const GSize date_sz = graphics_text_layout_get_content_size(
      date_buf, date_font, measure_box, GTextOverflowModeWordWrap,
      GTextAlignmentCenter);
  int16_t date_center = BOTTOM_REGION_Y + DATE_CENTER_OFF;
  GRect date_box = GRect(0, date_center - BOTTOM_REGION_H / 2,
                         SCR_W, BOTTOM_REGION_H);
#if defined(PBL_HEALTH)
  static char steps_buf[16];
  snprintf(steps_buf, sizeof(steps_buf), "%lu steps",
           (unsigned long)health_service_sum_today(HealthMetricStepCount));
  const GSize steps_sz = graphics_text_layout_get_content_size(
      steps_buf, date_font, measure_box, GTextOverflowModeWordWrap,
      GTextAlignmentCenter);
  const int16_t steps_center = BOTTOM_REGION_Y + STEPS_CENTER_OFF;
  GRect steps_box = GRect(0, steps_center - BOTTOM_REGION_H / 2,
                          SCR_W, BOTTOM_REGION_H);
  const int16_t date_text_top = date_box.origin.y +
      (date_box.size.h - date_sz.h) / 2;
  const int16_t steps_text_top = steps_box.origin.y +
      (steps_box.size.h - steps_sz.h) / 2;
  const int16_t date_text_bottom = date_text_top + date_sz.h;
  if (steps_text_top <= date_text_bottom) {
    const int16_t raise_date_by = date_text_bottom + 1 - steps_text_top;
    date_box.origin.y -= raise_date_by;
  }
#endif
  prv_draw_text_centered(ctx, date_buf, date_font, date_box, ink);
#if defined(PBL_HEALTH)
  prv_draw_text_centered(ctx, steps_buf, date_font, steps_box, ink);
#endif
  /* Battery: top-right corner. */
  GRect battery_box = GRect(0, BATTERY_TOP, SCR_W - BATTERY_RIGHT_INSET, 40);
  prv_draw_battery(ctx, battery_box, ink);
#endif
}

/* Shake overlay: a weather card covering the whole screen. Order is
 * temperature, description, AQI, place name. Below the top-anchored temp
 * band, desc/AQI/place are measured and packed on every shape: zero gap
 * between description and AQI, OVERLAY_GAP after that, and the row block is
 * lifted by OVERLAY_ROW_RAISE for wrapped place names. Row positions adapt to
 * measured text; fonts, band, gaps and raise stay per-platform. If no
 * weather has ever been received, draw a diagnostic status instead
 * (message counts and the "k:" tuple dump), since the watch itself has no
 * shell access. */
static void prv_draw_overlay(GContext *ctx) {
  const bool night = prv_is_night(time(NULL));
  const GColor bg = night ? GColorBlack : GColorWhite;
  const GColor ink = night ? GColorWhite : GColorBlack;

  graphics_context_set_fill_color(ctx, bg);
  graphics_fill_rect(ctx, GRect(0, 0, SCR_W, SCR_H), 0, GCornerNone);

  if (s_weather_temp[0] == '\0' && s_weather_desc[0] == '\0' &&
      s_place_name[0] == '\0') {
    GRect full = GRect(0, 0, SCR_W, SCR_H);
    char status[64];
    if (s_messages_received == 0) {
      snprintf(status, sizeof(status), "No data from\nphone yet\n(no messages)");
      prv_draw_text_centered(ctx, status, fonts_get_system_font(DATE_FONT), full, ink);
    } else {
      snprintf(status, sizeof(status), "Phone reached,\nbut no weather\n(%lu msgs%s)",
               (unsigned long)s_messages_received,
               s_messages_dropped > 0 ? ", " : "");
      if (s_messages_dropped > 0) {
        snprintf(status + strlen(status), sizeof(status) - strlen(status),
                 "%lu dropped", (unsigned long)s_messages_dropped);
      }
      GRect status_box = GRect(0, 0, SCR_W, (SCR_H * 5) / 10);
      prv_draw_text_centered(ctx, status, fonts_get_system_font(DATE_FONT), status_box, ink);
      if (s_diag[0]) {
        GRect diag_box = GRect(3, (SCR_H * 5) / 10, SCR_W - 6, (SCR_H * 5) / 10);
        prv_draw_text_centered(ctx, s_diag, fonts_get_system_font(DATE_FONT), diag_box, ink);
      }
    }
    return;
  }

  GFont temp_font = fonts_get_system_font(OVERLAY_TEMP_FONT);
  GFont text_font = fonts_get_system_font(OVERLAY_TEXT_FONT);

  GRect temp_box = GRect(0, OVERLAY_TEMP_Y, SCR_W, TEMP_BAND_H);
  prv_draw_text_centered(ctx, s_weather_temp, temp_font, temp_box, ink);

  GRect measure = GRect(0, 0, SCR_W - 8, 2000);
  const char *rows[3] = { s_weather_desc, s_aqi, s_place_name };
  uint8_t src[3];
  int16_t row_h[3];
  int n = 0;
  int16_t block_h = 0;
  for (int i = 0; i < 3; i++) {
    if (rows[i][0]) {
      src[n] = (uint8_t)i;
      row_h[n] = graphics_text_layout_get_content_size(
          rows[i], text_font, measure, GTextOverflowModeWordWrap,
          GTextAlignmentCenter).h;
      block_h += row_h[n];
      n++;
    }
  }
  int16_t gaps_total = 0;
  for (int k = 0; k + 1 < n; k++) {
    gaps_total += (src[k] == 0) ? OVERLAY_GAP_DA : OVERLAY_GAP;
  }
  const int16_t avail = SCR_H - TEMP_BAND_H;
  int16_t y = TEMP_BAND_H + (avail - block_h - gaps_total) / 2 - OVERLAY_ROW_RAISE;
  for (int i = 0; i < n; i++) {
    prv_draw_text_hcentered(ctx, rows[src[i]], text_font, y, row_h[i], ink);
    y += row_h[i] + ((i + 1 < n) ? ((src[i] == 0) ? OVERLAY_GAP_DA : OVERLAY_GAP) : 0);
  }
}

/* Redraw dispatcher: overlay weather card when one is showing, otherwise
 * the normal face. */
static void prv_update_proc(Layer *layer, GContext *ctx) {
  (void)layer;
  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  if (!t) {
    return;
  }
  if (s_overlay_active) {
    prv_draw_overlay(ctx);
  } else {
    prv_draw_normal(ctx, t);
  }
}

/* A tap shows the weather overlay immediately during the day and after a
 * 2-second delay at night. It stays visible for 5 seconds; taps while it is
 * showing are ignored. */
static void prv_hide_overlay(void *data) {
  (void)data;
  s_overlay_hide_timer = NULL;
  s_overlay_active = false;
  layer_mark_dirty(s_canvas);
}

static void prv_show_overlay(void *data) {
  (void)data;
  s_overlay_show_timer = NULL;
  s_overlay_active = true;
  layer_mark_dirty(s_canvas);
  s_overlay_hide_timer = app_timer_register(5000, prv_hide_overlay, NULL);
}

static void prv_tap_handler(AccelAxisType axis, int32_t direction) {
  (void)axis;
  (void)direction;
  if (s_overlay_active) {
    return;
  }
  if (s_overlay_show_timer) {
    app_timer_cancel(s_overlay_show_timer);
    s_overlay_show_timer = NULL;
  }
  if (s_overlay_hide_timer) {
    app_timer_cancel(s_overlay_hide_timer);
    s_overlay_hide_timer = NULL;
  }
  if (prv_is_night(time(NULL))) {
    /* Night: delay the overlay by 2 s. */
    s_overlay_show_timer = app_timer_register(2000, prv_show_overlay, NULL);
  } else {
    /* Day: show immediately, no delay. */
    prv_show_overlay(NULL);
  }
}

/* One repaint per minute (plus on load). Sufficient because the only
 * time-varying elements are the minute line, date and day/night colour.
 * Skipped while prv_redraw_suppressed() holds (quiet time / on the charger);
 * when it lifts the next tick repaints because the drawn minute/hour no
 * longer matches. */
static void prv_tick_handler(struct tm *tick_time, TimeUnits units_changed) {
  (void)units_changed;
  if (s_overlay_active || prv_redraw_suppressed()) {
    return;
  }
  if (tick_time->tm_hour == s_last_drawn_hour &&
      tick_time->tm_min == s_last_drawn_min) {
    return;
  }
  s_last_drawn_hour = tick_time->tm_hour;
  s_last_drawn_min = tick_time->tm_min;
  layer_mark_dirty(s_canvas);
}

/* Update %/CHRG immediately on plug/unplug, then suppress battery redraws
 * while the charger remains connected. Quiet time and the weather overlay
 * still take precedence. */
static void prv_battery_handler(BatteryChargeState charge) {
  const bool was_plugged = s_is_plugged;
  s_is_plugged = charge.is_plugged;
  if (s_overlay_active || quiet_time_is_active()) {
    return;
  }
  if (s_is_plugged && was_plugged) {
    return;
  }
  layer_mark_dirty(s_canvas);
}

/* Entry for every phone->watch message (one combined weather payload from
 * src/pkjs/index.js). Field identification scheme is in the top-of-file
 * comment: numeric IDs 10000..10005 are the primary path; the marker/value
 * scan below is fallback + diagnostics. */
static void prv_app_message_handler(DictionaryIterator *iter, void *context) {
  (void)context;
  APP_LOG(APP_LOG_LEVEL_INFO, "OldEyes: appmessage received");
  s_messages_received++;
  s_diag[0] = '\0';
  snprintf(s_diag, sizeof(s_diag), "k:");
  size_t dlen = strlen(s_diag);
  /* Primary path: raw NUMERIC IDs (10000..10005) from src/pkjs/index.js,
   * which the phone passes verbatim; symbolic names were dropped ("k:
   * empty"). Values are marker-prefixed ("T:" temp, "D:" desc, "L:" place,
   * "A:" aqi), stripped below. dict_find is order-independent. */
  int32_t sunvals[2] = {0, 0};
  int suncount = 0;
  Tuple *tk;
  if ((tk = dict_find(iter, 10000)) && tk->type == TUPLE_INT) {
    s_sunrise = (time_t)tk->value->int32;
  }
  if ((tk = dict_find(iter, 10001)) && tk->type == TUPLE_INT) {
    s_sunset = (time_t)tk->value->int32;
  }
  if ((tk = dict_find(iter, 10002)) && tk->type == TUPLE_CSTRING &&
      strncmp(tk->value->cstring, "T:", 2) == 0) {
    snprintf(s_weather_temp, sizeof(s_weather_temp), "%s", tk->value->cstring + 2);
  }
  if ((tk = dict_find(iter, 10003)) && tk->type == TUPLE_CSTRING &&
      strncmp(tk->value->cstring, "D:", 2) == 0) {
    snprintf(s_weather_desc, sizeof(s_weather_desc), "%s", tk->value->cstring + 2);
  }
  if ((tk = dict_find(iter, 10004)) && tk->type == TUPLE_CSTRING &&
      strncmp(tk->value->cstring, "L:", 2) == 0) {
    snprintf(s_place_name, sizeof(s_place_name), "%s", tk->value->cstring + 2);
  }
  if ((tk = dict_find(iter, 10005)) && tk->type == TUPLE_CSTRING &&
      strncmp(tk->value->cstring, "A:", 2) == 0) {
    snprintf(s_aqi, sizeof(s_aqi), "%s", tk->value->cstring + 2);
  }
  Tuple *t = dict_read_first(iter);
  /* Fallback + diagnostics: also scan every tuple (by marker/value) so a
   * different ID scheme or tuple order still parses, and record the k: map. */
  while (t) {
    if (dlen < sizeof(s_diag) - 20) {
      int n = snprintf(s_diag + dlen, sizeof(s_diag) - dlen, " %lu:%s",
                       (unsigned long)t->key,
                       t->type == TUPLE_INT ? "i" :
                       (t->type == TUPLE_CSTRING ? "s" : "-"));
      if (n > 0) {
        dlen += (size_t)n;
      }
    }
    if (t->type == TUPLE_INT) {
      int32_t v = t->value->int32;
      if (v > 1000000000 && suncount < 2) {
        sunvals[suncount++] = v;
      }
    } else if (t->type == TUPLE_CSTRING) {
      const char *c = t->value->cstring;
      if (strncmp(c, "T:", 2) == 0) {
        snprintf(s_weather_temp, sizeof(s_weather_temp), "%s", c + 2);
      } else if (strncmp(c, "D:", 2) == 0) {
        snprintf(s_weather_desc, sizeof(s_weather_desc), "%s", c + 2);
      } else if (strncmp(c, "L:", 2) == 0) {
        snprintf(s_place_name, sizeof(s_place_name), "%s", c + 2);
      } else if (strncmp(c, "A:", 2) == 0) {
        snprintf(s_aqi, sizeof(s_aqi), "%s", c + 2);
      }
    }
    t = dict_read_next(iter);
  }
  if (dlen <= 2) {
    snprintf(s_diag, sizeof(s_diag), "k: empty");
  }
  if (suncount == 2) {
    s_sunrise = sunvals[0] <= sunvals[1] ? sunvals[0] : sunvals[1];
    s_sunset = sunvals[0] <= sunvals[1] ? sunvals[1] : sunvals[0];
  } else if (suncount == 1) {
    s_sunrise = s_sunset = sunvals[0];
  }
  APP_LOG(APP_LOG_LEVEL_INFO,
          "OldEyes: temp='%s' desc='%s' aqi='%s' place='%s' sun=%ld/%ld diag='%s'",
          s_weather_temp, s_weather_desc, s_aqi, s_place_name,
          (long)s_sunrise, (long)s_sunset, s_diag);
  /* Accept data immediately but defer painting during overlays, quiet time or
   * charging; the next allowed redraw uses these stored values. */
  if (!s_overlay_active && !prv_redraw_suppressed()) {
    layer_mark_dirty(s_canvas);
  }
}

/* Should not happen with the 512 B inbox and the small payload, but if a
 * message is dropped the counter keeps the overlay diagnostics honest. */
static void prv_inbox_dropped_cb(AppMessageResult reason, void *context) {
  (void)context;
  s_messages_dropped++;
  APP_LOG(APP_LOG_LEVEL_ERROR, "OldEyes: inbox dropped: %d", (int)reason);
}

/* Window setup: create the canvas layer, force the first paint (so the face
 * is never blank on load), register AppMessage handlers with generous
 * buffers, and subscribe to shakes, the minute timer and battery changes. */
static void prv_window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);

  s_canvas = layer_create(GRect(0, 0, SCR_W, SCR_H));
  layer_set_update_proc(s_canvas, prv_update_proc);
  layer_add_child(window_layer, s_canvas);

  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  if (t) {
    /* First paint is always drawn, even in quiet time / on the charger, so
     * the face is never blank on load; record it as the last drawn minute. */
    s_is_plugged = battery_state_service_peek().is_plugged;
    s_last_drawn_hour = t->tm_hour;
    s_last_drawn_min = t->tm_min;
    layer_mark_dirty(s_canvas);
  }

  app_message_register_inbox_received(prv_app_message_handler);
  app_message_register_inbox_dropped(prv_inbox_dropped_cb);
  /* Generous buffer sizes: the MINIMUM inbox (124 B) silently drops weather
   * payloads (temp + desc + 2 epochs + long city name can exceed it). 512 B
   * inbox comfortably fits everything. The watch never sends messages, so the
   * outbox is disabled to avoid allocating an unused buffer. */
  app_message_open(512, 0);
  accel_tap_service_subscribe(prv_tap_handler);
  tick_timer_service_subscribe(MINUTE_UNIT, prv_tick_handler);
  battery_state_service_subscribe(prv_battery_handler);
  APP_LOG(APP_LOG_LEVEL_INFO, "OldEyes: window loaded, services subscribed");
  s_overlay_hide_timer = NULL;
  s_overlay_show_timer = NULL;
}

static void prv_window_unload(Window *window) {
  (void)window;
  if (s_overlay_show_timer) {
    app_timer_cancel(s_overlay_show_timer);
    s_overlay_show_timer = NULL;
  }
  if (s_overlay_hide_timer) {
    app_timer_cancel(s_overlay_hide_timer);
    s_overlay_hide_timer = NULL;
  }
  accel_tap_service_unsubscribe();
  tick_timer_service_unsubscribe();
  battery_state_service_unsubscribe();
  layer_destroy(s_canvas);
}

/* App lifecycle: create the window, then sit in the event loop. */
static void init(void) {
  s_window = window_create();
  window_set_window_handlers(s_window, (WindowHandlers) {
    .load = prv_window_load,
    .unload = prv_window_unload
  });
  window_stack_push(s_window, true);
}

static void deinit(void) {
  window_destroy(s_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}
