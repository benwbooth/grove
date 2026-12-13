#include "ben_common.hpp"

int64_t ui_selectcheck__grove_select_bar(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_selectcheck__grove_select_bar", "src/ui_selectcheck.ben", 6);
  BEN_TRACE_LINE(7);
  auto bar = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, bar, th.card_bg);
  BEN_TRACE_LINE(9);
  ui__ui_set_border(t, bar, th.accent);
  BEN_TRACE_LINE(10);
  ui__ui_set_radius(t, bar, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(12);
  auto lbl = ui__ui_label(t, (ben::to_str(__ben_field_or_len(ctl.selected_paths)) + ben::String(" selected")), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(13);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(13LL), true);
  BEN_TRACE_LINE(14);
  ui__ui_set_fg(t, lbl, th.fg);
  BEN_TRACE_LINE(15);
  ui__ui_append(t, bar, lbl);
  BEN_TRACE_LINE(17);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Batch Rename"), static_cast<int64_t>(106LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:batch_rename")));
  BEN_TRACE_LINE(18);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Compare"), static_cast<int64_t>(80LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:diff")));
  BEN_TRACE_LINE(19);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Share"), static_cast<int64_t>(68LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:share")));
  BEN_TRACE_LINE(20);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Trash"), static_cast<int64_t>(68LL), static_cast<int64_t>(26LL), false, true, ben::String("op:trash")));
  BEN_TRACE_LINE(21);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Done"), static_cast<int64_t>(68LL), static_cast<int64_t>(26LL), true, true, ben::String("selection:toggle")));
  BEN_TRACE_LINE(22);
  return bar;
}

