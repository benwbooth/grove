#include "ben_common.hpp"

int64_t ui_playerwindow__grove_player_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_playerwindow__grove_player_window", "src/ui_playerwindow.ben", 9);
  BEN_TRACE_LINE(10);
  auto wrap = ui__ui_column(t, static_cast<int64_t>(12LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(11);
  ui__ui_set_bg(t, wrap, Color{static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(18LL), static_cast<int64_t>(255LL)});
  BEN_TRACE_LINE(13);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(14);
  ui__ui_set_bg(t, hdr, th.glass_bg);
  BEN_TRACE_LINE(15);
  ui__ui_set_radius(t, hdr, static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(16);
  auto title = ben::String("Grove Player");
  BEN_TRACE_LINE(17);
  if ((!ctl.companion_path.empty())) {
    title = (ben::String("Grove Player — ") + ben::to_str(core_fs__grove_basename(ctl.companion_path)));
  }
  BEN_TRACE_LINE(19);
  auto ttl = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(20);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(14LL), true);
  BEN_TRACE_LINE(21);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(22);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(23);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Inspector"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), false, true, ben::String("sheet:info")));
  BEN_TRACE_LINE(24);
  ui__ui_append(t, hdr, ui__ui_pill_button(t, ben::String("Back to Files"), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), true, true, ben::String("companion:close")));
  BEN_TRACE_LINE(25);
  ui__ui_append(t, wrap, hdr);
  BEN_TRACE_LINE(27);
  auto stage = ui__ui_card(t, static_cast<int64_t>(24LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(28);
  ui__ui_set_bg(t, stage, Color{static_cast<int64_t>(22LL), static_cast<int64_t>(23LL), static_cast<int64_t>(27LL), static_cast<int64_t>(255LL)});
  BEN_TRACE_LINE(29);
  ui__ui_set_border(t, stage, th.glass_border);
  BEN_TRACE_LINE(30);
  ui__ui_append(t, stage, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(31);
  auto center_t = ui__ui_label(t, core_fs__grove_basename(ctl.companion_path), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(32);
  ui__ui_set_font(t, center_t, static_cast<int64_t>(20LL), true);
  BEN_TRACE_LINE(33);
  ui__ui_set_align(t, center_t, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(34);
  ui__ui_set_fg(t, center_t, th.fg);
  BEN_TRACE_LINE(35);
  ui__ui_append(t, stage, center_t);
  BEN_TRACE_LINE(36);
  auto media_txt = ben::String("Ready to play via libmpv / FFmpeg");
  BEN_TRACE_LINE(37);
  if ((!ctl.companion_path.empty())) {
    media_txt = core_previews__grove_media_summary(ctl.companion_path);
  }
  BEN_TRACE_LINE(39);
  auto mpv_info = media__mpv_probe();
  BEN_TRACE_LINE(40);
  if (mpv_info.available) {
    media_txt = (ben::to_str(media_txt) + ben::String("  •  libmpv C-API ready"));
  }
  BEN_TRACE_LINE(42);
  auto sub = ui__ui_label(t, media_txt, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(43);
  ui__ui_set_align(t, sub, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(44);
  ui__ui_set_fg(t, sub, th.fg_muted);
  BEN_TRACE_LINE(45);
  ui__ui_append(t, stage, sub);
  BEN_TRACE_LINE(46);
  ui__ui_append(t, stage, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(47);
  ui__ui_append(t, wrap, stage);
  BEN_TRACE_LINE(49);
  auto bar = ui__ui_row(t, static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(48LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(50);
  ui__ui_set_bg(t, bar, th.glass_bg);
  BEN_TRACE_LINE(51);
  ui__ui_set_border(t, bar, th.glass_border);
  BEN_TRACE_LINE(52);
  ui__ui_set_radius(t, bar, static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(53);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("−15s"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), false, true, ben::String("player:back15")));
  BEN_TRACE_LINE(54);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Play / Pause"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), true, true, ben::String("player:toggle")));
  BEN_TRACE_LINE(55);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("+15s"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), false, true, ben::String("player:fwd15")));
  BEN_TRACE_LINE(56);
  auto prog = ui__ui_progress(t, static_cast<int64_t>(35LL), static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(57);
  auto pn = t.nodes[prog];
  BEN_TRACE_LINE(58);
  pn.flex = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(59);
  t.nodes.set(prog, pn);
  BEN_TRACE_LINE(60);
  ui__ui_append(t, bar, prog);
  BEN_TRACE_LINE(61);
  ui__ui_append(t, bar, ui__ui_pill_button(t, ben::String("Trim"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), false, true, ben::String("player:trim")));
  BEN_TRACE_LINE(62);
  ui__ui_append(t, wrap, bar);
  BEN_TRACE_LINE(63);
  return wrap;
}

