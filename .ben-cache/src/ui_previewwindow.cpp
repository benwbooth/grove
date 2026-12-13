#include "ben_common.hpp"

int64_t ui_previewwindow__grove_preview_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_previewwindow__grove_preview_window", "src/ui_previewwindow.ben", 7);
  BEN_TRACE_LINE(8);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(9);
  ui__ui_set_bg(t, wrap, th.bg);
  BEN_TRACE_LINE(11);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(12);
  ui__ui_set_bg(t, hdr, th.header_bg);
  BEN_TRACE_LINE(13);
  ui__ui_set_radius(t, hdr, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(14);
  auto title = ben::String("Grove Preview");
  BEN_TRACE_LINE(15);
  if ((!ctl.companion_path.empty())) {
    title = (ben::String("Grove Preview — ") + ben::to_str(core_fs__grove_basename(ctl.companion_path)));
  }
  BEN_TRACE_LINE(17);
  auto ttl = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(18);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(19);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(20);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(21);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Markup"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:markup")));
  BEN_TRACE_LINE(22);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Inspector"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:info")));
  BEN_TRACE_LINE(23);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Back to Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), true, true, ben::String("companion:close")));
  BEN_TRACE_LINE(24);
  ui__ui_append(t, wrap, hdr);
  BEN_TRACE_LINE(26);
  auto body = ui__ui_row(t, static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(27);
  auto thumb_col = ui__ui_column(t, static_cast<int64_t>(6LL), static_cast<int64_t>(10LL), static_cast<int64_t>(180LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(28);
  ui__ui_set_bg(t, thumb_col, th.sidebar_bg);
  BEN_TRACE_LINE(29);
  ui__ui_set_border(t, thumb_col, th.sidebar_border);
  BEN_TRACE_LINE(30);
  ui__ui_set_radius(t, thumb_col, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(31);
  ui__ui_append(t, thumb_col, ui__ui_label(t, ben::String("Pages / Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL)));
  BEN_TRACE_LINE(32);
  ui__ui_append(t, thumb_col, ui__ui_pill_button(t, core_fs__grove_basename(ctl.companion_path), static_cast<int64_t>(156LL), static_cast<int64_t>(26LL), true, false, ben::String("")));
  BEN_TRACE_LINE(33);
  ui__ui_append(t, thumb_col, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(34);
  ui__ui_append(t, body, thumb_col);
  BEN_TRACE_LINE(36);
  auto canvas_card = ui__ui_card(t, static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(12LL));
  BEN_TRACE_LINE(37);
  ui__ui_set_bg(t, canvas_card, th.card_bg);
  BEN_TRACE_LINE(38);
  ui__ui_set_border(t, canvas_card, th.card_border);
  BEN_TRACE_LINE(39);
  auto info = ctl.preview_info;
  BEN_TRACE_LINE(40);
  ui__ui_append(t, canvas_card, ui__ui_label(t, (ben::to_str(info.kind) + ben::String(" • ") + ben::to_str(info.size_str) + ben::String(" • ") + ben::to_str(info.syntax_lang)), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL)));
  BEN_TRACE_LINE(41);
  ui__ui_append(t, canvas_card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(42);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(43);
  int64_t li = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(44);
  { auto __ben_iter = ctl.preview_lines;
  for (const auto& ln : __ben_iter) {
    if ((li > static_cast<int64_t>(28LL))) {
      break;
    }
    auto ll = ui__ui_label(t, (ben::to_str(li) + ben::String("  ") + ben::to_str(ln)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, ll, static_cast<int64_t>(12LL), false);
    ui__ui_set_fg(t, ll, th.fg);
    ui__ui_append(t, sv, ll);
    li += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(52);
  if (ctl.preview_lines.empty()) {
    ui__ui_append(t, sv, ui__ui_label(t, (ben::String("Document viewer ready: ") + ben::to_str(ctl.companion_path)), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL)));
  }
  BEN_TRACE_LINE(54);
  ui__ui_append(t, canvas_card, sv);
  BEN_TRACE_LINE(55);
  ui__ui_append(t, body, canvas_card);
  BEN_TRACE_LINE(56);
  ui__ui_append(t, wrap, body);
  BEN_TRACE_LINE(57);
  return wrap;
}

