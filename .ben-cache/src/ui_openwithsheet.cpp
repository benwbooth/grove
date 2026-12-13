#include "ben_common.hpp"

int64_t ui_openwithsheet__grove_open_with_sheet(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_openwithsheet__grove_open_with_sheet", "src/ui_openwithsheet.ben", 7);
  BEN_TRACE_LINE(8);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(9);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(10);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(11);
  cn.fixed_w = static_cast<int64_t>(440LL);
  BEN_TRACE_LINE(12);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(13);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(14);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(16);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(17);
  auto ttl = ui__ui_label(t, ben::String("Open With"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(18);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(16LL), true);
  BEN_TRACE_LINE(19);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(20);
  auto xb = ui_theme__grove_close_btn(t, ben::String("sheet:close"));
  BEN_TRACE_LINE(21);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(22);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(23);
  ui__ui_append(t, card, hdr);
  BEN_TRACE_LINE(24);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(26);
  int64_t ai = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(27);
  { auto __ben_iter = ctl.apps_list;
  for (const auto& app : __ben_iter) {
    if ((ai >= static_cast<int64_t>(10LL))) {
      break;
    }
    auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
    ui__ui_set_bg(t, row, th.pill_bg);
    ui__ui_set_radius(t, row, static_cast<int64_t>(7LL));
    ui__ui_set_action(t, row, ben::String("sheet:close"));
    auto lbl = ui__ui_label(t, app.name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, lbl, th.fg);
    ui__ui_append(t, row, lbl);
    ui__ui_append(t, card, row);
    ai += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(40);
  if (ctl.apps_list.empty()) {
    auto emp = ui__ui_label(t, ben::String("No desktop applications listed for this type."), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, emp, th.fg_muted);
    ui__ui_append(t, card, emp);
  }
  BEN_TRACE_LINE(45);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(46);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(47);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Close"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(48);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(49);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(50);
  return bd;
}

