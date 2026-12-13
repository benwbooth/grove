#include "ben_common.hpp"

int64_t ui_quicklook__grove_quicklook_sheet(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_quicklook__grove_quicklook_sheet", "src/ui_quicklook.ben", 6);
  BEN_TRACE_LINE(7);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(8);
  auto card = ui__ui_card(t, static_cast<int64_t>(18LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(9);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(10);
  cn.fixed_w = static_cast<int64_t>(680LL);
  BEN_TRACE_LINE(11);
  cn.fixed_h = static_cast<int64_t>(460LL);
  BEN_TRACE_LINE(12);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(13);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(14);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(16);
  auto info = ctl.preview_info;
  BEN_TRACE_LINE(17);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(18);
  auto title = info.name;
  BEN_TRACE_LINE(19);
  if (title.empty()) {
    title = ben::String("Quick Look");
  }
  BEN_TRACE_LINE(21);
  auto ttl = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(22);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(16LL), true);
  BEN_TRACE_LINE(23);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(24);
  auto lang_b = ui__ui_pill_button(t, info.syntax_lang, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), false, false, ben::String(""));
  BEN_TRACE_LINE(25);
  ui__ui_set_bg(t, lang_b, th.pill_bg);
  BEN_TRACE_LINE(26);
  ui__ui_set_fg(t, lang_b, th.fg_muted);
  BEN_TRACE_LINE(27);
  auto mk_b = ui__ui_pill_button(t, ben::String("Markup"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), false, true, ben::String("sheet:markup"));
  BEN_TRACE_LINE(28);
  auto inf_b = ui__ui_pill_button(t, ben::String("Info"), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), false, true, ben::String("sheet:info"));
  BEN_TRACE_LINE(29);
  auto xb = ui_theme__grove_close_btn(t, ben::String("sheet:close"));
  BEN_TRACE_LINE(30);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(31);
  if ((!info.syntax_lang.empty())) {
    ui__ui_append(t, hdr, lang_b);
  }
  BEN_TRACE_LINE(33);
  ui__ui_append(t, hdr, mk_b);
  BEN_TRACE_LINE(34);
  ui__ui_append(t, hdr, inf_b);
  BEN_TRACE_LINE(35);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(36);
  ui__ui_append(t, card, hdr);
  BEN_TRACE_LINE(37);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(39);
  auto sub = ui__ui_label(t, (ben::to_str(info.kind) + ben::String(" • ") + ben::to_str(info.size_str) + ben::String(" • ") + ben::to_str(info.full_path)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(40);
  ui__ui_set_font(t, sub, static_cast<int64_t>(11LL), false);
  BEN_TRACE_LINE(41);
  ui__ui_set_fg(t, sub, th.fg_muted);
  BEN_TRACE_LINE(42);
  ui__ui_append(t, card, sub);
  BEN_TRACE_LINE(44);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(3LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(45);
  ui__ui_set_bg(t, sv, th.bg);
  BEN_TRACE_LINE(46);
  ui__ui_set_radius(t, sv, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(47);
  if ((!ctl.preview_lines.empty())) {
    int64_t li = static_cast<int64_t>(1LL);
    { auto __ben_iter = ctl.preview_lines;
    for (const auto& ln : __ben_iter) {
      if ((li > static_cast<int64_t>(24LL))) {
        break;
      }
      auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      auto num = ui__ui_label(t, ben::to_str(li), static_cast<int64_t>(34LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
      ui__ui_set_font(t, num, static_cast<int64_t>(11LL), false);
      ui__ui_set_fg(t, num, th.fg_dim);
      ui__ui_set_align(t, num, static_cast<int64_t>(2LL));
      auto txt = ui__ui_label(t, ln, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
      ui__ui_set_font(t, txt, static_cast<int64_t>(12LL), false);
      ui__ui_set_fg(t, txt, th.fg);
      ui__ui_append(t, row, num);
      ui__ui_append(t, row, txt);
      ui__ui_append(t, sv, row);
      li += static_cast<int64_t>(1LL);
    } }
  } else {
    if ((!ctl.archive_entries.empty())) {
      int64_t ai = static_cast<int64_t>(0LL);
      { auto __ben_iter = ctl.archive_entries;
      for (const auto& ae : __ben_iter) {
        if ((ai >= static_cast<int64_t>(20LL))) {
          break;
        }
        auto al = ui__ui_label(t, (ben::to_str(ae.name) + ben::String(" (") + ben::to_str(ae.kind) + ben::String(")")), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
        ui__ui_set_font(t, al, static_cast<int64_t>(12LL), false);
        ui__ui_set_fg(t, al, th.fg);
        ui__ui_append(t, sv, al);
        ai += static_cast<int64_t>(1LL);
      } }
    } else {
      auto msg = ui__ui_label(t, (ben::String("Preview ready for ") + ben::to_str(info.name) + ben::String(" (") + ben::to_str(info.preview_kind) + ben::String(")")), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
      ui__ui_set_fg(t, msg, th.fg_muted);
      ui__ui_append(t, sv, msg);
    }
  }
  BEN_TRACE_LINE(78);
  ui__ui_append(t, card, sv);
  BEN_TRACE_LINE(80);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(81);
  return bd;
}

