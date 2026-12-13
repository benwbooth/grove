#include "ben_common.hpp"

int64_t ui_bottompreview__grove_bottom_preview(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_bottompreview__grove_bottom_preview", "src/ui_bottompreview.ben", 6);
  BEN_TRACE_LINE(7);
  auto box = ui__ui_row(t, static_cast<int64_t>(12LL), static_cast<int64_t>(10LL), static_cast<int64_t>(92LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, box, th.card_bg);
  BEN_TRACE_LINE(9);
  ui__ui_set_border(t, box, th.card_border);
  BEN_TRACE_LINE(10);
  ui__ui_set_radius(t, box, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(12);
  auto info = ctl.preview_info;
  BEN_TRACE_LINE(13);
  auto col = ui__ui_column(t, static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(14);
  auto title = info.name;
  BEN_TRACE_LINE(15);
  if (title.empty()) {
    title = ctl.listing.title;
  }
  BEN_TRACE_LINE(17);
  auto nm = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(18);
  ui__ui_set_font(t, nm, static_cast<int64_t>(13LL), true);
  BEN_TRACE_LINE(19);
  ui__ui_set_fg(t, nm, th.fg);
  BEN_TRACE_LINE(20);
  auto sub = ui__ui_label(t, (ben::to_str(info.kind) + ben::String("  ") + ben::to_str(info.size_str) + ben::String("  ") + ben::to_str(info.modified)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(21);
  ui__ui_set_font(t, sub, static_cast<int64_t>(11LL), false);
  BEN_TRACE_LINE(22);
  ui__ui_set_fg(t, sub, th.fg_muted);
  BEN_TRACE_LINE(23);
  ui__ui_append(t, col, nm);
  BEN_TRACE_LINE(24);
  ui__ui_append(t, col, sub);
  BEN_TRACE_LINE(25);
  ui__ui_append(t, box, col);
  BEN_TRACE_LINE(26);
  ui__ui_append(t, box, ui__ui_pill_button(t, ben::String("Quick Look"), static_cast<int64_t>(96LL), static_cast<int64_t>(26LL), true, true, ben::String("sheet:quicklook")));
  BEN_TRACE_LINE(27);
  ui__ui_append(t, box, ui__ui_pill_button(t, ben::String("Close"), static_cast<int64_t>(64LL), static_cast<int64_t>(26LL), false, true, ben::String("panel:bottom_preview")));
  BEN_TRACE_LINE(28);
  return box;
}

