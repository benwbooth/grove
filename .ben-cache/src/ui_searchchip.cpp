#include "ben_common.hpp"

int64_t ui_searchchip__grove_search_chips_bar(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_searchchip__grove_search_chips_bar", "src/ui_searchchip.ben", 6);
  BEN_TRACE_LINE(7);
  auto bar = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, bar, th.header_bg);
  BEN_TRACE_LINE(9);
  ui__ui_set_radius(t, bar, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(11);
  if (ctl.filter_open) {
    auto flbl = ui__ui_label(t, ben::String("Filter:"), static_cast<int64_t>(46LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, flbl, static_cast<int64_t>(12LL), true);
    ui__ui_set_fg(t, flbl, th.fg_muted);
    auto ftf = ui__ui_textfield(t, ctl.filter_text, ben::String("Filter by name (*, ?)…"), (ctl.text_focus == ben::String("filter")), ben::String("focus:filter"), ben::String(""));
    auto ftn = t.nodes[ftf];
    ftn.fixed_h = static_cast<int64_t>(26LL);
    ftn.flex = static_cast<int64_t>(1LL);
    t.nodes.set(ftf, ftn);
    auto fx = ui_theme__grove_close_btn(t, ben::String("filter:toggle"));
    ui__ui_append(t, bar, flbl);
    ui__ui_append(t, bar, ftf);
    ui__ui_append(t, bar, fx);
    return bar;
  }
  BEN_TRACE_LINE(26);
  auto slbl = ui__ui_label(t, ben::String("Search:"), static_cast<int64_t>(52LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(27);
  ui__ui_set_font(t, slbl, static_cast<int64_t>(12LL), true);
  BEN_TRACE_LINE(28);
  ui__ui_set_fg(t, slbl, th.fg_muted);
  BEN_TRACE_LINE(29);
  ui__ui_append(t, bar, slbl);
  BEN_TRACE_LINE(31);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Folders"), static_cast<int64_t>(68LL), static_cast<int64_t>(24LL), (ctl.search_kind == ben::String("folder")), true, ben::String("search_kind:folder")));
  BEN_TRACE_LINE(32);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Images"), static_cast<int64_t>(68LL), static_cast<int64_t>(24LL), (ctl.search_kind == ben::String("image")), true, ben::String("search_kind:image")));
  BEN_TRACE_LINE(33);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Docs"), static_cast<int64_t>(56LL), static_cast<int64_t>(24LL), (ctl.search_kind == ben::String("document")), true, ben::String("search_kind:document")));
  BEN_TRACE_LINE(34);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Code"), static_cast<int64_t>(56LL), static_cast<int64_t>(24LL), (ctl.search_kind == ben::String("code")), true, ben::String("search_kind:code")));
  BEN_TRACE_LINE(35);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Archives"), static_cast<int64_t>(74LL), static_cast<int64_t>(24LL), (ctl.search_kind == ben::String("archive")), true, ben::String("search_kind:archive")));
  BEN_TRACE_LINE(36);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Contents"), static_cast<int64_t>(74LL), static_cast<int64_t>(24LL), ctl.search_content, true, ben::String("search:toggle_content")));
  BEN_TRACE_LINE(37);
  ui__ui_append(t, bar, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(38);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Clear"), static_cast<int64_t>(58LL), static_cast<int64_t>(24LL), false, true, ben::String("search:clear")));
  BEN_TRACE_LINE(39);
  return bar;
}

