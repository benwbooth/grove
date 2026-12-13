#include "ben_common.hpp"

int64_t ui_gitwindow__grove_git_window(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_gitwindow__grove_git_window", "src/ui_gitwindow.ben", 6);
  BEN_TRACE_LINE(7);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(8);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(9);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(10);
  cn.fixed_w = static_cast<int64_t>(540LL);
  BEN_TRACE_LINE(11);
  cn.fixed_h = static_cast<int64_t>(400LL);
  BEN_TRACE_LINE(12);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(13);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(14);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(16);
  auto gi = ctl.git_info;
  BEN_TRACE_LINE(17);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(18);
  auto title = ben::String("Git Repository");
  BEN_TRACE_LINE(19);
  if (gi.is_repo) {
    title = (ben::String("Git — ") + ben::to_str(gi.branch) + ben::String(" (") + ben::to_str(gi.changed_count) + ben::String(" changed)"));
  }
  BEN_TRACE_LINE(21);
  auto ttl = ui__ui_label(t, title, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(22);
  ui__ui_set_font(t, ttl, static_cast<int64_t>(15LL), true);
  BEN_TRACE_LINE(23);
  ui__ui_set_fg(t, ttl, th.fg);
  BEN_TRACE_LINE(24);
  auto xb = ui_theme__grove_close_btn(t, ben::String("sheet:close"));
  BEN_TRACE_LINE(25);
  ui__ui_append(t, hdr, ttl);
  BEN_TRACE_LINE(26);
  ui__ui_append(t, hdr, xb);
  BEN_TRACE_LINE(27);
  ui__ui_append(t, card, hdr);
  BEN_TRACE_LINE(28);
  ui__ui_append(t, card, ui__ui_divider(t, false));
  BEN_TRACE_LINE(30);
  auto sv = ui__ui_scroll(t, static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(3LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(31);
  ui__ui_set_bg(t, sv, th.bg);
  BEN_TRACE_LINE(32);
  ui__ui_set_radius(t, sv, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(33);
  if ((!gi.is_repo)) {
    ui__ui_append(t, sv, ui__ui_label(t, ben::String("Current folder is not a Git repository."), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL)));
  } else {
    if (ben::RsValue::field_or_lines(gi).empty()) {
      ui__ui_append(t, sv, ui__ui_label(t, ben::String("Working tree clean."), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL)));
    } else {
      int64_t i = static_cast<int64_t>(0LL);
      { auto __ben_iter = ben::RsValue::field_or_lines(gi);
      for (const auto& ln : __ben_iter) {
        if ((i >= static_cast<int64_t>(20LL))) {
          break;
        }
        auto ll = ui__ui_label(t, ln, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
        ui__ui_set_font(t, ll, static_cast<int64_t>(12LL), false);
        ui__ui_set_fg(t, ll, th.fg);
        ui__ui_append(t, sv, ll);
        i += static_cast<int64_t>(1LL);
      } }
    }
  }
  BEN_TRACE_LINE(47);
  ui__ui_append(t, card, sv);
  BEN_TRACE_LINE(49);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(50);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Stage All"), static_cast<int64_t>(88LL), static_cast<int64_t>(28LL), false, true, ben::String("git:stage")));
  BEN_TRACE_LINE(51);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Pull"), static_cast<int64_t>(68LL), static_cast<int64_t>(28LL), false, true, ben::String("git:pull")));
  BEN_TRACE_LINE(52);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(53);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Close"), static_cast<int64_t>(78LL), static_cast<int64_t>(28LL), true, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(54);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(55);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(56);
  return bd;
}

