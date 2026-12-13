#include "ben_common.hpp"

int64_t ui_filechooser__grove_file_chooser_bar(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_filechooser__grove_file_chooser_bar", "src/ui_filechooser.ben", 6);
  BEN_TRACE_LINE(7);
  auto bar = ui__ui_row(t, static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, bar, th.header_bg);
  BEN_TRACE_LINE(9);
  ui__ui_set_border(t, bar, th.divider);
  BEN_TRACE_LINE(11);
  auto sel_lbl = (ben::String("Choose a file or folder in ") + ben::to_str(ctl.listing.title));
  BEN_TRACE_LINE(12);
  if ((!ctl.selected_path.empty())) {
    sel_lbl = (ben::String("Selected: ") + ben::to_str(ctl.selected_path));
  }
  BEN_TRACE_LINE(14);
  auto lbl = ui__ui_label(t, sel_lbl, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(15);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(16);
  ui__ui_set_fg(t, lbl, th.fg);
  BEN_TRACE_LINE(17);
  ui__ui_append(t, bar, lbl);
  BEN_TRACE_LINE(18);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Cancel"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), false, true, ben::String("window:close")));
  BEN_TRACE_LINE(19);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Open"), static_cast<int64_t>(82LL), static_cast<int64_t>(28LL), true, true, ben::String("window:close")));
  BEN_TRACE_LINE(20);
  return bar;
}

