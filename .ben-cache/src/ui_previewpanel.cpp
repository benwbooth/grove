#include "ben_common.hpp"

int64_t ui_previewpanel__grove_preview_panel(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_previewpanel__grove_preview_panel", "src/ui_previewpanel.ben", 6);
  BEN_TRACE_LINE(7);
  auto pnl = ui__ui_column(t, static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(260LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  ui__ui_set_bg(t, pnl, th.sidebar_bg);
  BEN_TRACE_LINE(9);
  ui__ui_set_border(t, pnl, th.sidebar_border);
  BEN_TRACE_LINE(10);
  ui__ui_set_radius(t, pnl, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(12);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(13);
  auto ttl = ui__ui_label(t, ben::String("Information"), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(14);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(13LL), true);
  BEN_TRACE_LINE(15);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(16);
  auto xb = ui_theme__grove_close_btn(t, ben::String("panel:info"));
  BEN_TRACE_LINE(17);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(18);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(19);
  ui__ui_append(t, pnl, hdr);
  BEN_TRACE_LINE(20);
  ui__ui_append(t, pnl, ui__ui_divider(t, false));
  BEN_TRACE_LINE(22);
  auto info = ctl.preview_info;
  BEN_TRACE_LINE(23);
  if (info.name.empty()) {
    auto emp = ui__ui_label(t, (ben::to_str(ctl.listing.folder_count) + ben::String(" folders, ") + ben::to_str(ctl.listing.file_count) + ben::String(" files")), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, emp, th.fg_muted);
    ui__ui_append(t, pnl, emp);
    ui__ui_append(t, pnl, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
    return pnl;
  }
  BEN_TRACE_LINE(30);
  auto nm = ui__ui_label(t, info.name, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(31);
  ui__ui_set_font(t, nm, static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(32);
  ui__ui_set_fg(t, nm, th.fg);
  BEN_TRACE_LINE(33);
  ui__ui_append(t, pnl, nm);
  BEN_TRACE_LINE(35);
  auto k = ui__ui_label(t, (ben::to_str(info.kind) + ben::String(" • ") + ben::to_str(info.size_str)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(36);
  ui__ui_set_font(t, k, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(37);
  ui__ui_set_fg(t, k, th.fg_muted);
  BEN_TRACE_LINE(38);
  ui__ui_append(t, pnl, k);
  BEN_TRACE_LINE(40);
  if ((!info.modified.empty())) {
    auto m = ui__ui_label(t, (ben::String("Modified: ") + ben::to_str(info.modified)), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, m, static_cast<int64_t>(11LL), false);
    ui__ui_set_fg(t, m, th.fg_dim);
    ui__ui_append(t, pnl, m);
  }
  BEN_TRACE_LINE(46);
  if ((!info.perms.empty())) {
    auto pr = ui__ui_label(t, (ben::String("Perms: ") + ben::to_str(info.perms) + ben::String(" (") + ben::to_str(info.owner) + ben::String(")")), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, pr, static_cast<int64_t>(11LL), false);
    ui__ui_set_fg(t, pr, th.fg_dim);
    ui__ui_append(t, pnl, pr);
  }
  BEN_TRACE_LINE(52);
  if ((!ctl.preview_lines.empty())) {
    ui__ui_append(t, pnl, ui__ui_divider(t, false));
    auto sl = ui__ui_label(t, (ben::to_str(info.syntax_lang) + ben::String(" (") + ben::to_str(info.line_count) + ben::String(" lines)")), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, sl, static_cast<int64_t>(11LL), true);
    ui__ui_set_fg(t, sl, th.accent);
    ui__ui_append(t, pnl, sl);
    int64_t li = static_cast<int64_t>(0LL);
    { auto __ben_iter = ctl.preview_lines;
    for (const auto& ln : __ben_iter) {
      if ((li >= static_cast<int64_t>(14LL))) {
        break;
      }
      auto ll = ui__ui_label(t, ln, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
      ui__ui_set_font(t, ll, static_cast<int64_t>(11LL), false);
      ui__ui_set_fg(t, ll, th.fg_muted);
      ui__ui_append(t, pnl, ll);
      li += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(68);
  ui__ui_append(t, pnl, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(69);
  auto acts = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(70);
  ui__ui_append(t, acts, ui__ui_pill_button(t, ben::String("Quick Look"), static_cast<int64_t>(110LL), static_cast<int64_t>(26LL), true, true, ben::String("sheet:quicklook")));
  BEN_TRACE_LINE(71);
  ui__ui_append(t, acts, ui__ui_pill_button(t, ben::String("Get Info"), static_cast<int64_t>(96LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:info")));
  BEN_TRACE_LINE(72);
  ui__ui_append(t, pnl, acts);
  BEN_TRACE_LINE(73);
  return pnl;
}

