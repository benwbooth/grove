#include "ben_common.hpp"

int64_t ui_terminalpanel__grove_terminal_panel(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_terminalpanel__grove_terminal_panel", "src/ui_terminalpanel.ben", 6);
  BEN_TRACE_LINE(7);
  auto pnl = ui__ui_column(t, static_cast<int64_t>(4LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  auto pn = t.nodes[pnl];
  BEN_TRACE_LINE(9);
  pn.fixed_h = static_cast<int64_t>(175LL);
  BEN_TRACE_LINE(10);
  t.nodes.set(pnl, pn);
  BEN_TRACE_LINE(11);
  ui__ui_set_bg(t, pnl, Color{static_cast<int64_t>(20LL), static_cast<int64_t>(21LL), static_cast<int64_t>(24LL), static_cast<int64_t>(255LL)});
  BEN_TRACE_LINE(12);
  ui__ui_set_border(t, pnl, th.divider);
  BEN_TRACE_LINE(13);
  ui__ui_set_radius(t, pnl, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(15);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(16);
  auto ttl = ui__ui_label(t, (ben::String("Terminal — ") + ben::to_str(ctl.current_path)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(17);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(12LL), true);
  BEN_TRACE_LINE(18);
  ui__ui_set_fg(t, ttl, th.fg_muted);
  BEN_TRACE_LINE(19);
  auto xb = ui_theme__grove_close_btn(t, ben::String("panel:terminal"));
  BEN_TRACE_LINE(20);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(21);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(22);
  ui__ui_append(t, pnl, hdr);
  BEN_TRACE_LINE(24);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(25);
  int64_t start = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(26);
  if ((__ben_field_or_len(ctl.terminal_output) > static_cast<int64_t>(6LL))) {
    start = (__ben_field_or_len(ctl.terminal_output) - static_cast<int64_t>(6LL));
  }
  BEN_TRACE_LINE(28);
  auto i = start;
  BEN_TRACE_LINE(29);
  while ((i < __ben_field_or_len(ctl.terminal_output))) {
    auto ll = ui__ui_label(t, ctl.terminal_output[i], static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, ll, static_cast<int64_t>(11LL), false);
    ui__ui_set_fg(t, ll, th.fg);
    ui__ui_append(t, sv, ll);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(35);
  ui__ui_append(t, pnl, sv);
  BEN_TRACE_LINE(37);
  auto inp_row = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(38);
  auto pr = ui__ui_label(t, ben::String("$ "), static_cast<int64_t>(16LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(39);
  ui__ui_set_font(t, pr, static_cast<int64_t>(12LL), true);
  BEN_TRACE_LINE(40);
  ui__ui_set_fg(t, pr, th.green);
  BEN_TRACE_LINE(41);
  auto tf = ui__ui_textfield(t, ctl.terminal_input, (ben::String("Run shell command in ") + ben::to_str(ctl.listing.title) + ben::String("…")), (ctl.text_focus == ben::String("terminal")), ben::String("focus:terminal"), ben::String(""));
  BEN_TRACE_LINE(42);
  auto tn = t.nodes[tf];
  BEN_TRACE_LINE(43);
  tn.fixed_h = static_cast<int64_t>(26LL);
  BEN_TRACE_LINE(44);
  tn.flex = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(45);
  t.nodes.set(tf, tn);
  BEN_TRACE_LINE(46);
  ui__ui_append(t, inp_row, pr);
  BEN_TRACE_LINE(47);
  ui__ui_append(t, inp_row, tf);
  BEN_TRACE_LINE(48);
  ui__ui_append(t, pnl, inp_row);
  BEN_TRACE_LINE(49);
  return pnl;
}

