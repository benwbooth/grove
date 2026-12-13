#include "ben_common.hpp"

int64_t ui_infowindow___info_kv(UiTree& t, const ben::String& k, const ben::String& v, const GroveTheme& th) {
  BEN_TRACE_FN("ui_infowindow___info_kv", "src/ui_infowindow.ben", 6);
  BEN_TRACE_LINE(7);
  auto row = ui__ui_row(t, static_cast<int64_t>(10LL), static_cast<int64_t>(2LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(8);
  auto kl = ui__ui_label(t, k, static_cast<int64_t>(110LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(9);
  ui__ui_set_font(t, kl, static_cast<int64_t>(12LL), true);
  BEN_TRACE_LINE(10);
  ui__ui_set_fg(t, kl, th.fg_muted);
  BEN_TRACE_LINE(11);
  ui__ui_set_align(t, kl, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(12);
  auto vl = ui__ui_label(t, v, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(13);
  ui__ui_set_font(t, vl, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(14);
  ui__ui_set_fg(t, vl, th.fg);
  BEN_TRACE_LINE(15);
  ui__ui_append(t, row, kl);
  BEN_TRACE_LINE(16);
  ui__ui_append(t, row, vl);
  BEN_TRACE_LINE(17);
  return row;
}

int64_t ui_infowindow__grove_info_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_infowindow__grove_info_window", "src/ui_infowindow.ben", 19);
  BEN_TRACE_LINE(20);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(21);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(22);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(23);
  cn.fixed_w = static_cast<int64_t>(480LL);
  BEN_TRACE_LINE(24);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(25);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(26);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(28);
  auto info = ctl.preview_info;
  BEN_TRACE_LINE(29);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(30);
  auto ttl = ui__ui_label(t, (ben::to_str(info.name) + ben::String(" Info")), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(31);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(16LL), true);
  BEN_TRACE_LINE(32);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(33);
  auto xb = ui_theme__grove_close_btn(t, ben::String("sheet:close"));
  BEN_TRACE_LINE(34);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(35);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(36);
  ui__ui_append(t, card, hdr);
  BEN_TRACE_LINE(37);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(39);
  ui__ui_append(t, card, ui_infowindow___info_kv(t, ben::String("Kind:"), info.kind, th));
  BEN_TRACE_LINE(40);
  ui__ui_append(t, card, ui_infowindow___info_kv(t, ben::String("Size:"), (ben::to_str(info.size_str) + ben::String(" (") + ben::to_str(info.size_bytes) + ben::String(" bytes)")), th));
  BEN_TRACE_LINE(41);
  ui__ui_append(t, card, ui_infowindow___info_kv(t, ben::String("Where:"), info.full_path, th));
  BEN_TRACE_LINE(42);
  ui__ui_append(t, card, ui_infowindow___info_kv(t, ben::String("Modified:"), info.modified, th));
  BEN_TRACE_LINE(43);
  ui__ui_append(t, card, ui_infowindow___info_kv(t, ben::String("Permissions:"), (ben::to_str(info.perms) + ben::String(" (") + ben::to_str(info.owner) + ben::String(")")), th));
  BEN_TRACE_LINE(44);
  if ((!info.sha256.empty())) {
    ui__ui_append(t, card, ui_infowindow___info_kv(t, ben::String("SHA-256:"), info.sha256, th));
  }
  BEN_TRACE_LINE(47);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(48);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(49);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Open With…"), static_cast<int64_t>(102LL), static_cast<int64_t>(28LL), false, true, ben::String("sheet:open_with")));
  BEN_TRACE_LINE(50);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(51);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Close"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(52);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(53);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(54);
  return bd;
}

