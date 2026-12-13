#include "ben_common.hpp"

int64_t ui_diffview__grove_diff_view(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_diffview__grove_diff_view", "src/ui_diffview.ben", 6);
  BEN_TRACE_LINE(7);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(8);
  auto card = ui__ui_card(t, static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(9);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(10);
  cn.fixed_w = static_cast<int64_t>(660LL);
  BEN_TRACE_LINE(11);
  cn.fixed_h = static_cast<int64_t>(440LL);
  BEN_TRACE_LINE(12);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(13);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(14);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(16);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(17);
  auto ttl = ui__ui_label(t, ben::String("Compare Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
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
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(27);
  ui__ui_set_bg(t, sv, th.bg);
  BEN_TRACE_LINE(28);
  ui__ui_set_radius(t, sv, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(29);
  int64_t li = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(30);
  { auto __ben_iter = ben::RsValue::field_or_lines(ctl.diff_text);
  for (const auto& ln : __ben_iter) {
    if ((li >= static_cast<int64_t>(30LL))) {
      break;
    }
    auto ll = ui__ui_label(t, ln, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, ll, static_cast<int64_t>(11LL), false);
    if (ben::str_starts_with(ln, ben::String("+"))) {
      ui__ui_set_fg(t, ll, th.green);
    } else {
      if (ben::str_starts_with(ln, ben::String("-"))) {
        ui__ui_set_fg(t, ll, th.danger);
      } else {
        ui__ui_set_fg(t, ll, th.fg_muted);
      }
    }
    ui__ui_append(t, sv, ll);
    li += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(43);
  ui__ui_append(t, card, sv);
  BEN_TRACE_LINE(44);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(45);
  return bd;
}

