#include "ben_common.hpp"

int64_t ui_welcome__grove_welcome_sheet(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_welcome__grove_welcome_sheet", "src/ui_welcome.ben", 6);
  BEN_TRACE_LINE(7);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(8);
  auto card = ui__ui_card(t, static_cast<int64_t>(22LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(9);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(10);
  cn.fixed_w = static_cast<int64_t>(460LL);
  BEN_TRACE_LINE(11);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(12);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(13);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(15);
  auto ttl = ui__ui_label(t, ben::String("Welcome to Grove"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(16);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(18LL), true);
  BEN_TRACE_LINE(17);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(18);
  ui__ui_append(t, card, ttl);
  BEN_TRACE_LINE(20);
  auto desc = ui__ui_wrap_label(t, ben::String("A Finder-style file manager with Dolphin's power: Icons, List, Miller Columns, Gallery, Tabs, Split View, Terminal, Preview, Player, Archiver, and Disk Utility."), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(21);
  ui__ui_set_fg(t, desc, th.fg_muted);
  BEN_TRACE_LINE(22);
  ui__ui_append(t, card, desc);
  BEN_TRACE_LINE(24);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(25);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(26);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Get Started"), static_cast<int64_t>(110LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(27);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(28);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(29);
  return bd;
}

