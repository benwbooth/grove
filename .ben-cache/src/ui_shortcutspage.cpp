#include "ben_common.hpp"

int64_t ui_shortcutspage___sc_row(UiTree& t, const ben::String& act, const ben::String& keys, const GroveTheme& th) {
  BEN_TRACE_FN("ui_shortcutspage___sc_row", "src/ui_shortcutspage.ben", 6);
  BEN_TRACE_LINE(7);
  auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  auto al = ui__ui_label(t, act, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(9);
  ui__ui_set_fg(t, al, th.fg);
  BEN_TRACE_LINE(10);
  auto kl = ui__ui_pill_button(t, keys, static_cast<int64_t>(110LL), static_cast<int64_t>(22LL), false, false, ben::String(""));
  BEN_TRACE_LINE(11);
  ui__ui_set_bg(t, kl, th.pill_bg);
  BEN_TRACE_LINE(12);
  ui__ui_set_fg(t, kl, th.fg_muted);
  BEN_TRACE_LINE(13);
  ui__ui_append(t, row, al);
  BEN_TRACE_LINE(14);
  ui__ui_append(t, row, kl);
  BEN_TRACE_LINE(15);
  return row;
}

int64_t ui_shortcutspage__grove_shortcuts_page(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_shortcutspage__grove_shortcuts_page", "src/ui_shortcutspage.ben", 17);
  BEN_TRACE_LINE(18);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(19);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(20);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(21);
  cn.fixed_w = static_cast<int64_t>(480LL);
  BEN_TRACE_LINE(22);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(23);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(24);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(26);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(27);
  auto ttl = ui__ui_label(t, ben::String("Keyboard Shortcuts"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(28);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(16LL), true);
  BEN_TRACE_LINE(29);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(30);
  auto xb = ui_theme__grove_close_btn(t, ben::String("sheet:close"));
  BEN_TRACE_LINE(31);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(32);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(33);
  ui__ui_append(t, card, hdr);
  BEN_TRACE_LINE(34);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(36);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Quick Look"), ben::String("Space"), th));
  BEN_TRACE_LINE(37);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Split View"), ben::String("F3"), th));
  BEN_TRACE_LINE(38);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Terminal Panel"), ben::String("F4"), th));
  BEN_TRACE_LINE(39);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Information Panel"), ben::String("F11"), th));
  BEN_TRACE_LINE(40);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Help & Shortcuts"), ben::String("F1"), th));
  BEN_TRACE_LINE(41);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Show Hidden Files"), ben::String("Ctrl+H"), th));
  BEN_TRACE_LINE(42);
  ui__ui_append(t, card, ui_shortcutspage___sc_row(t, ben::String("Filter Bar"), ben::String("Ctrl+I"), th));
  BEN_TRACE_LINE(44);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(45);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(46);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Done"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(47);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(48);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(49);
  return bd;
}

