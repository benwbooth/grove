#include "ben_common.hpp"

int64_t ui_burnsheet__grove_burn_sheet(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_burnsheet__grove_burn_sheet", "src/ui_burnsheet.ben", 7);
  BEN_TRACE_LINE(8);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(9);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(10);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(11);
  cn.fixed_w = static_cast<int64_t>(460LL);
  BEN_TRACE_LINE(12);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(13);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(14);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(16);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(17);
  auto ttl = ui__ui_label(t, ben::String("Burn to Disc"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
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
  auto drives = core_archives__grove_optical_drives();
  BEN_TRACE_LINE(27);
  auto dmsg = ben::String("Optical burner not detected — save as an .iso disc image instead.");
  BEN_TRACE_LINE(28);
  if ((!drives.empty())) {
    dmsg = (ben::String("Detected optical drive: ") + ben::to_str(ben::get_idx<0>(drives)));
  }
  BEN_TRACE_LINE(30);
  auto dl = ui__ui_wrap_label(t, dmsg, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(31);
  ui__ui_set_fg(t, dl, th.fg_muted);
  BEN_TRACE_LINE(32);
  ui__ui_append(t, card, dl);
  BEN_TRACE_LINE(34);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(35);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(36);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Cancel"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), false, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(37);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Create ISO…"), static_cast<int64_t>(110LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(38);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(39);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(40);
  return bd;
}

