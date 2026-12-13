#include "ben_common.hpp"

int64_t ui_batchrename__grove_batch_rename_sheet(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_batchrename__grove_batch_rename_sheet", "src/ui_batchrename.ben", 7);
  BEN_TRACE_LINE(8);
  auto bd = ui__ui_sheet_backdrop(t);
  BEN_TRACE_LINE(9);
  auto card = ui__ui_card(t, static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(10);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(11);
  cn.fixed_w = static_cast<int64_t>(540LL);
  BEN_TRACE_LINE(12);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(13);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(14);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(16);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(17);
  auto ttl = ui__ui_label(t, (ben::String("Rename ") + ben::to_str(__ben_field_or_len(ctl.selected_paths)) + ben::String(" Items")), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL));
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
  auto mode_row = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(27);
  ui__ui_append(t, mode_row, ui__ui_pill_button(t, ben::String("Original"), static_cast<int64_t>(78LL), static_cast<int64_t>(26LL), (ctl.rename_case == ben::String("")), true, ben::String("batch_rename:case_none")));
  BEN_TRACE_LINE(28);
  ui__ui_append(t, mode_row, ui__ui_pill_button(t, ben::String("lowercase"), static_cast<int64_t>(84LL), static_cast<int64_t>(26LL), (ctl.rename_case == ben::String("lower")), true, ben::String("batch_rename:case_lower")));
  BEN_TRACE_LINE(29);
  ui__ui_append(t, mode_row, ui__ui_pill_button(t, ben::String("UPPERCASE"), static_cast<int64_t>(92LL), static_cast<int64_t>(26LL), (ctl.rename_case == ben::String("upper")), true, ben::String("batch_rename:case_upper")));
  BEN_TRACE_LINE(30);
  ui__ui_append(t, mode_row, ui__ui_pill_button(t, ben::String("Numbered"), static_cast<int64_t>(84LL), static_cast<int64_t>(26LL), (ctl.rename_case == ben::String("number")), true, ben::String("batch_rename:case_number")));
  BEN_TRACE_LINE(31);
  ui__ui_append(t, card, mode_row);
  BEN_TRACE_LINE(33);
  auto previews = core_ops__grove_batch_rename_preview(ctl.selected_paths, ctl.rename_find, ctl.rename_replace, ben::String(""), ben::String(""), ctl.rename_case);
  BEN_TRACE_LINE(34);
  int64_t pi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(35);
  { auto __ben_iter = previews;
  for (const auto& pr : __ben_iter) {
    if ((pi >= static_cast<int64_t>(8LL))) {
      break;
    }
    auto row = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL));
    auto ol = ui__ui_label(t, pr.old_name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, ol, th.fg_muted);
    auto ar = ui__ui_label(t, ben::String("→"), static_cast<int64_t>(20LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, ar, th.accent);
    auto nw = ui__ui_label(t, pr.new_name, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
    ui__ui_set_fg(t, nw, th.fg);
    ui__ui_append(t, row, ol);
    ui__ui_append(t, row, ar);
    ui__ui_append(t, row, nw);
    ui__ui_append(t, card, row);
    pi += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(51);
  auto ftr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(52);
  ui__ui_append(t, ftr, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(53);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Cancel"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), false, true, ben::String("sheet:close")));
  BEN_TRACE_LINE(54);
  ui__ui_append(t, ftr, ui__ui_pill_button(t, ben::String("Rename"), static_cast<int64_t>(90LL), static_cast<int64_t>(28LL), true, true, ben::String("batch_rename:apply")));
  BEN_TRACE_LINE(55);
  ui__ui_append(t, card, ftr);
  BEN_TRACE_LINE(56);
  ui__ui_append(t, bd, card);
  BEN_TRACE_LINE(57);
  return bd;
}

