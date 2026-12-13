#include "ben_common.hpp"

int64_t ui_tabstrip__grove_tab_strip(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_tabstrip__grove_tab_strip", "src/ui_tabstrip.ben", 6);
  BEN_TRACE_LINE(7);
  auto bar = ui__ui_row(t, static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, bar, th.header_bg);
  BEN_TRACE_LINE(9);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(10);
  { auto __ben_iter = ctl.tabs;
  for (const auto& tb : __ben_iter) {
    auto active = (i == ctl.active_tab);
    auto tab = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
    ui__ui_set_radius(t, tab, static_cast<int64_t>(6LL));
    ui__ui_set_action(t, tab, (ben::String("tab:select:") + ben::to_str(i)));
    if (active) {
      ui__ui_set_bg(t, tab, th.pill_bg);
    } else {
      ui__ui_set_bg(t, tab, th.bg);
    }
    auto lbl = ui__ui_label(t, tb.title, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
    ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), active);
    if (active) {
      ui__ui_set_fg(t, lbl, th.fg);
    } else {
      ui__ui_set_fg(t, lbl, th.fg_muted);
    }
    ui__ui_set_align(t, lbl, static_cast<int64_t>(1LL));
    ui__ui_append(t, tab, lbl);
    if ((__ben_field_or_len(ctl.tabs) > static_cast<int64_t>(1LL))) {
      auto xbtn = ui_theme__grove_close_btn(t, (ben::String("tab:close:") + ben::to_str(i)));
      ui__ui_set_fg(t, xbtn, th.fg_dim);
      ui__ui_append(t, tab, xbtn);
    }
    ui__ui_append(t, bar, tab);
    i += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(33);
  auto add_btn = ui__ui_pill_button(t, ben::String("+"), static_cast<int64_t>(26LL), static_cast<int64_t>(24LL), false, true, ben::String("tab:new"));
  BEN_TRACE_LINE(34);
  ui__ui_set_bg(t, add_btn, th.pill_bg);
  BEN_TRACE_LINE(35);
  ui__ui_set_fg(t, add_btn, th.fg);
  BEN_TRACE_LINE(36);
  ui__ui_append(t, bar, add_btn);
  BEN_TRACE_LINE(37);
  return bar;
}

