#include "simple_analog.h"


#include "pebble.h"


static Window *window;
static Layer *s_simple_bg_layer, *s_date_layer, *s_hands_layer, *battery_background;
static TextLayer *s_day_label, *s_num_label, *s_since_label, *s_since_label2, *s_since_label3, *s_since_label4, *s_since_label5, *s_since_label6, *s_since_label7, *battery_layer;

static GPath *s_tick_paths[NUM_CLOCK_TICKS];
static GPath *s_minute_arrow, *s_hour_arrow;
static char s_num_buffer[4], s_day_buffer[6], s_since_buffer[6];
static char battery_format[] = "100%";


static void battery_handler(BatteryChargeState state){
  int percent = state.charge_percent;
  snprintf(battery_format, sizeof(battery_format), "%d%%", percent);
  text_layer_set_text(battery_layer, battery_format);
  //text_layer_set_text(battery_layer, "100%");
}





static void bg_update_proc(Layer *layer, GContext *ctx) {
  graphics_context_set_fill_color(ctx, GColorDukeBlue);
  graphics_fill_rect(ctx, layer_get_bounds(layer), 0, GCornerNone);
  // graphics_context_set_fill_color(ctx, GColorBlack);
  for (int i = 0; i < NUM_CLOCK_TICKS; ++i) {
    gpath_draw_filled(ctx, s_tick_paths[i]);
  }
}

static void hands_update_proc(Layer *layer, GContext *ctx) {
  GRect bounds = layer_get_bounds(layer);
  GPoint center = grect_center_point(&bounds);
  int16_t second_hand_length = bounds.size.w / 2;


  time_t now = time(NULL);
  struct tm *t = localtime(&now);
  int32_t second_angle = TRIG_MAX_ANGLE * t->tm_sec / 60;
  GPoint second_hand = {
    .x = (int16_t)(sin_lookup(second_angle) * (int32_t)second_hand_length / TRIG_MAX_RATIO) + center.x,
    .y = (int16_t)(-cos_lookup(second_angle) * (int32_t)second_hand_length / TRIG_MAX_RATIO) + center.y,
  };



  // second hand (uses too much battery?)
  graphics_context_set_stroke_color(ctx, GColorWhite);
  graphics_draw_line(ctx, second_hand, center);

  // minute/hour hand
  graphics_context_set_fill_color(ctx, GColorWhite);
  graphics_context_set_stroke_color(ctx, GColorBlack);

  gpath_rotate_to(s_hour_arrow, (TRIG_MAX_ANGLE * (((t->tm_hour % 12) * 6) + (t->tm_min / 10))) / (12 * 6));
  gpath_draw_filled(ctx, s_hour_arrow);
  gpath_draw_outline(ctx, s_hour_arrow);

  gpath_rotate_to(s_minute_arrow, TRIG_MAX_ANGLE * t->tm_min / 60);
  gpath_draw_filled(ctx, s_minute_arrow);
  gpath_draw_outline(ctx, s_minute_arrow);

  // dot in the middle
  graphics_context_set_fill_color(ctx, GColorBlack);
  graphics_fill_rect(ctx, GRect(bounds.size.w / 2 - 1, bounds.size.h / 2 - 1, 3, 3), 0, GCornerNone);
}

static void date_update_proc(Layer *layer, GContext *ctx) {
  time_t now = time(NULL);
  struct tm *t = localtime(&now);

  strftime(s_day_buffer, sizeof(s_day_buffer), "%a", t);
  text_layer_set_text(s_day_label, s_day_buffer);

  strftime(s_num_buffer, sizeof(s_num_buffer), "%d", t);
  text_layer_set_text(s_num_label, s_num_buffer);



int elapsedSecT = ((1863623136 - now)/86400);
int numdays = elapsedSecT; 
static char string_name[] = "000000000000";
snprintf(string_name, sizeof(string_name),"%d left", numdays);
text_layer_set_text(s_since_label, string_name);

int elapsedSecT2 = ((now - 1737392736)/86400) + 1;
int numdays2 = elapsedSecT2; 
static char string_name2[] = "000000000000";
snprintf(string_name2, sizeof(string_name2),"%d THIEF", numdays2);
text_layer_set_text(s_since_label2, string_name2);

int elapsedSecT3 = ((now - 1705813536)/86400);
int numdays3 = elapsedSecT3; 
static char string_name3[] = "000000000000";
snprintf(string_name3, sizeof(string_name3),"%d SMKG", numdays3);
text_layer_set_text(s_since_label3, string_name3);

int elapsedSecT4 = ((now - 1707714336)/86400);
int numdays4 = elapsedSecT4; 
static char string_name4[] = "000000000000";
snprintf(string_name4, sizeof(string_name4),"%d SURG", numdays4);
text_layer_set_text(s_since_label4, string_name4);

int elapsedSecT5 = ((now - 1683000336)/86400);
int numdays5 = elapsedSecT5; 
static char string_name5[] = "000000000000";
snprintf(string_name5, sizeof(string_name5),"%d RILEY", numdays5);
text_layer_set_text(s_since_label5, string_name5);

int elapsedSecT7 = ((1793682325 - now)/86400);
int numdays7 = elapsedSecT7; 
static char string_name7[] = "00000000000000";
snprintf(string_name7, sizeof(string_name7),"%d midterms", numdays7);
text_layer_set_text(s_since_label7, string_name7);

int perc = (numdays + numdays2);
double trial = 100 - (100 * numdays/((double) perc));
int trial2 = trial;
static char string_name6[] = ("00000000000000000000000000");

snprintf(string_name6, sizeof(string_name6),"%d%%", trial2);
//snprintf(string_name6, sizeof(string_name6),"%d", perc);
text_layer_set_text(s_since_label6, string_name6);


}



static void handle_second_tick(struct tm *tick_time, TimeUnits units_changed) {
  layer_mark_dirty(window_get_root_layer(window));
}
//static void handle_minute_tick(struct tm *tick_time, TimeUnits units_changed) {
//  layer_mark_dirty(window_get_root_layer(window));
//}



static void window_load(Window *window) {
  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);

  s_simple_bg_layer = layer_create(bounds);
  layer_set_update_proc(s_simple_bg_layer, bg_update_proc);
  layer_add_child(window_layer, s_simple_bg_layer);

  s_date_layer = layer_create(bounds);
  layer_set_update_proc(s_date_layer, date_update_proc);
  layer_add_child(window_layer, s_date_layer);

  s_day_label = text_layer_create(GRect(12, 65, 44, 34));
  text_layer_set_background_color(s_day_label, GColorClear);
  text_layer_set_text_color(s_day_label, GColorRichBrilliantLavender);
  text_layer_set_font(s_day_label, fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD));
  text_layer_set_text_alignment(s_day_label, GTextAlignmentLeft);
  layer_add_child(s_date_layer, text_layer_get_layer(s_day_label));

  s_num_label = text_layer_create(GRect(104, 65, 34, 34));
  text_layer_set_background_color(s_num_label, GColorClear);
  text_layer_set_text_color(s_num_label, GColorRichBrilliantLavender);
  text_layer_set_font(s_num_label, fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD));
  text_layer_set_text_alignment(s_num_label, GTextAlignmentRight); 
  layer_add_child(s_date_layer, text_layer_get_layer(s_num_label));

  
   s_since_label = text_layer_create(GRect(4,118,110,22));
   text_layer_set_background_color(s_since_label, GColorClear);
   text_layer_set_text_color(s_since_label, GColorYellow);  
   text_layer_set_font(s_since_label, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
   text_layer_set_text_alignment(s_since_label, GTextAlignmentLeft);
   layer_add_child(s_date_layer, text_layer_get_layer(s_since_label));

   s_since_label2 = text_layer_create(GRect(4,96,110,22));
   text_layer_set_background_color(s_since_label2, GColorClear);
   text_layer_set_text_color(s_since_label2, GColorYellow);  
   text_layer_set_font(s_since_label2, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
   text_layer_set_text_alignment(s_since_label2, GTextAlignmentLeft);
   layer_add_child(s_date_layer, text_layer_get_layer(s_since_label2));

   s_since_label3 = text_layer_create(GRect(4,2,110,22));
   text_layer_set_background_color(s_since_label3, GColorClear);
   text_layer_set_text_color(s_since_label3, GColorMintGreen);  
   text_layer_set_font(s_since_label3, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
   text_layer_set_text_alignment(s_since_label3, GTextAlignmentLeft);
   layer_add_child(s_date_layer, text_layer_get_layer(s_since_label3));

   s_since_label4 = text_layer_create(GRect(4,24,110,22));
   text_layer_set_background_color(s_since_label4, GColorClear);
   text_layer_set_text_color(s_since_label4, GColorMelon);  
   text_layer_set_font(s_since_label4, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
   text_layer_set_text_alignment(s_since_label4, GTextAlignmentLeft);
   layer_add_child(s_date_layer, text_layer_get_layer(s_since_label4));

   s_since_label5 = text_layer_create(GRect(4,46,110,22));
   text_layer_set_background_color(s_since_label5, GColorClear);
   text_layer_set_text_color(s_since_label5, GColorCyan);  
   text_layer_set_font(s_since_label5, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
   text_layer_set_text_alignment(s_since_label5, GTextAlignmentLeft);
   layer_add_child(s_date_layer, text_layer_get_layer(s_since_label5));


  s_since_label6 = text_layer_create(GRect(105,118,60,22));
  text_layer_set_background_color(s_since_label6, GColorClear);
  text_layer_set_text_color(s_since_label6, GColorWhite);  
  text_layer_set_font(s_since_label6, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
  text_layer_set_text_alignment(s_since_label6, GTextAlignmentLeft);
  layer_add_child(s_date_layer, text_layer_get_layer(s_since_label6));


  s_since_label7 = text_layer_create(GRect(4,140,140,22));
  text_layer_set_background_color(s_since_label7, GColorClear);
  text_layer_set_text_color(s_since_label7, GColorScreaminGreen);  
  text_layer_set_font(s_since_label7, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
  text_layer_set_text_alignment(s_since_label7, GTextAlignmentLeft);
  layer_add_child(s_date_layer, text_layer_get_layer(s_since_label7));


  //battery_background = text_layer_create(GRect(64,8,140,22));
  //text_layer_set_background_color(battery_background, GColorWhite);
  //text_layer_set_text_color(battery_background, GColorBlack);  
  //text_layer_set_font(battery_background, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
  //text_layer_set_text_alignment(battery_background, GTextAlignmentLeft);
  //layer_add_child(s_date_layer, text_layer_get_layer(battery_background));

  battery_layer = text_layer_create(GRect(95,2,50,22));
  text_layer_set_background_color(battery_layer, GColorClear);
  text_layer_set_text_color(battery_layer, GColorYellow);  
  text_layer_set_font(battery_layer, fonts_get_system_font(FONT_KEY_ROBOTO_CONDENSED_21));
  text_layer_set_text_alignment(battery_layer, GTextAlignmentRight);
  layer_add_child(s_date_layer, text_layer_get_layer(battery_layer));



  s_hands_layer = layer_create(bounds);
  layer_set_update_proc(s_hands_layer, hands_update_proc);
  layer_add_child(window_layer, s_hands_layer);
}



static void window_unload(Window *window) {
  layer_destroy(s_simple_bg_layer);
  layer_destroy(s_date_layer);

  text_layer_destroy(s_day_label);
  text_layer_destroy(s_num_label);
  text_layer_destroy(s_since_label);
  text_layer_destroy(s_since_label2);
  text_layer_destroy(s_since_label3);
  text_layer_destroy(s_since_label4);
  text_layer_destroy(s_since_label5);
  text_layer_destroy(s_since_label6);
  text_layer_destroy(s_since_label7);
  text_layer_destroy(battery_layer);
  //text_layer_destroy(battery_background);

  layer_destroy(s_hands_layer);
}

static void init() {
  window = window_create();
  window_set_window_handlers(window, (WindowHandlers) {
    .load = window_load,
    .unload = window_unload,
  });
  window_stack_push(window, true);

  s_day_buffer[0] = '\0';
  s_num_buffer[0] = '\0';
  s_since_buffer[0] = '\0'; 

  // init hand paths
  s_minute_arrow = gpath_create(&MINUTE_HAND_POINTS);
  s_hour_arrow = gpath_create(&HOUR_HAND_POINTS);

  Layer *window_layer = window_get_root_layer(window);
  GRect bounds = layer_get_bounds(window_layer);
  GPoint center = grect_center_point(&bounds);
  gpath_move_to(s_minute_arrow, center);
  gpath_move_to(s_hour_arrow, center);

  for (int i = 0; i < NUM_CLOCK_TICKS; ++i) {
    s_tick_paths[i] = gpath_create(&ANALOG_BG_POINTS[i]);
  }

tick_timer_service_subscribe(SECOND_UNIT, handle_second_tick);
// }
// tick_timer_service_subscribe(MINUTE_UNIT, handle_minute_tick);
battery_state_service_subscribe(battery_handler);

//Calls battery update function ....
BatteryChargeState state = battery_state_service_peek();
battery_handler(state);


}


static void deinit() {
  gpath_destroy(s_minute_arrow);
  gpath_destroy(s_hour_arrow);

  for (int i = 0; i < NUM_CLOCK_TICKS; ++i) {
    gpath_destroy(s_tick_paths[i]);
  }

  tick_timer_service_unsubscribe();
  battery_state_service_unsubscribe();
  window_destroy(window);
}

int main() {
  init();
  app_event_loop();
  deinit();
}
