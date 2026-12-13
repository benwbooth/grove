#include "ben_common.hpp"

int64_t ui_toolbarsheet__grove_toolbar_sheet(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_toolbarsheet__grove_toolbar_sheet", "src/ui_toolbarsheet.ben", 6);
  BEN_TRACE_LINE(7);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(8);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(9);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(10);
  cn.fixed_w = static_cast<int64_t>(500LL);
  BEN_TRACE_LINE(11);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(12);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(13);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(15);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(16);
  auto ttl = ui__ui_label(t, ben::String("Customize Toolbar"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(17);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(16LL), true);
  BEN_TRACE_LINE(18);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(19);
  auto xb = ui_theme__grove_close_btn(t, ben::String("sheet:close"));
  BEN_TRACE_LINE(20);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(21);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(22);
  ui__ui_append(t, card, hdr);
  BEN_TRACE_LINE(23);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(25);
  auto items = ui__ui_flow(t, static_cast<int64_t>(8LL), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(26);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("Back/Forward"), ben::String("Sidebar"), ben::String("Path"), ben::String("View Mode"), ben::String("Sort By"), ben::String("Split View"), ben::String("Selection"), ben::String("Actions"), ben::String("Search"), ben::String("New Folder"), ben::String("Get Info"), ben::String("Terminal"));
  for (const auto& item : __ben_iter) {
    auto b = ui__ui_pill_button(t, item, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, false, ben::String(""));
    ui__ui_set_bg(t, b, th.pill_bg);
    ui__ui_append(t, items, b);
  } }
  BEN_TRACE_LINE(30);
  ui__ui_append(t, card, items);
  BEN_TRACE_LINE(32);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(33);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(34);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Done"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(35);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(36);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(37);
  return bd;
}

