#include "ben_common.hpp"

int64_t ui_main_window__grove_column_list(UiTree& t, const DirListing& lst, const ben::String& sel_path, int64_t scroll_y, int64_t w, const ben::String& act_pfx, const GroveTheme& th) {
  BEN_TRACE_FN("ui_main_window__grove_column_list", "src/ui_main_window.ben", 45);
  BEN_TRACE_LINE(46);
  auto sv = ui__ui_scroll(t, scroll_y, static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(47);
  auto n = t.nodes[sv];
  BEN_TRACE_LINE(48);
  n.fixed_w = w;
  BEN_TRACE_LINE(49);
  t.nodes.set(sv, n);
  BEN_TRACE_LINE(51);
  int64_t idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(52);
  { auto __ben_iter = lst.entries;
  for (const auto& e : __ben_iter) {
    if ((idx >= static_cast<int64_t>(120LL))) {
      break;
    }
    auto is_sel = (e.full_path == sel_path);
    auto row = ui__ui_row(t, static_cast<int64_t>(7LL), static_cast<int64_t>(5LL), static_cast<int64_t>(23LL), static_cast<int64_t>(0LL));
    ui__ui_set_radius(t, row, static_cast<int64_t>(6LL));
    ui__ui_set_action(t, row, (act_pfx + e.full_path));
    if (is_sel) {
      ui__ui_set_bg(t, row, th.accent);
    }
    auto ico_spec = ben::String("@icon:document-open-folder-symbolic");
    auto ico_fg = th.folder_blue;
    if ((!e.is_dir)) {
      ico_spec = ben::String("@icon:document-new-symbolic|document-open-symbolic");
      ico_fg = th.fg_muted;
    }
    if (is_sel) {
      ico_fg = Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)};
    }
    auto ico = ui__ui_label(t, ico_spec, static_cast<int64_t>(15LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, ico, ico_fg);
    auto lbl = ui__ui_label(t, e.name, static_cast<int64_t>(0LL), static_cast<int64_t>(17LL), static_cast<int64_t>(1LL));
    ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), false);
    if (is_sel) {
      ui__ui_set_fg(t, lbl, Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)});
    } else {
      ui__ui_set_fg(t, lbl, th.fg);
    }
    ui__ui_append(t, row, ico);
    ui__ui_append(t, row, lbl);
    if (e.is_dir) {
      auto chev = ui__ui_label(t, ben::String("›"), static_cast<int64_t>(12LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
      ui__ui_set_font(t, chev, static_cast<int64_t>(13LL), false);
      if (is_sel) {
        ui__ui_set_fg(t, chev, Color{static_cast<int64_t>(240LL), static_cast<int64_t>(245LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)});
      } else {
        ui__ui_set_fg(t, chev, th.fg_dim);
      }
      ui__ui_append(t, row, chev);
    }
    ui__ui_append(t, sv, row);
    idx += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(90);
  return sv;
}

int64_t ui_main_window___toolbar_icon_btn(UiTree& t, const ben::String& icon_spec, bool active, bool enabled, const ben::String& action, const GroveTheme& th) {
  BEN_TRACE_FN("ui_main_window___toolbar_icon_btn", "src/ui_main_window.ben", 92);
  BEN_TRACE_LINE(93);
  auto b = ui__ui_pill_button(t, icon_spec, static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), false, enabled, action);
  BEN_TRACE_LINE(94);
  auto bn = t.nodes[b];
  BEN_TRACE_LINE(95);
  bn.padding = static_cast<int64_t>(6LL);
  BEN_TRACE_LINE(96);
  bn.radius = static_cast<int64_t>(14LL);
  BEN_TRACE_LINE(97);
  t.nodes.set(b, bn);
  BEN_TRACE_LINE(98);
  if (active) {
    ui__ui_set_bg(t, b, th.active_pill);
  } else {
    ui__ui_set_bg(t, b, ui__color_none());
  }
  BEN_TRACE_LINE(102);
  if (enabled) {
    ui__ui_set_fg(t, b, th.fg);
  } else {
    ui__ui_set_fg(t, b, th.fg_dim);
  }
  BEN_TRACE_LINE(106);
  return b;
}

int64_t ui_main_window___build_toolbar(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_main_window___build_toolbar", "src/ui_main_window.ben", 108);
  BEN_TRACE_LINE(109);
  auto hdr = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(46LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(110);
  ui__ui_set_bg(t, hdr, th.header_bg);
  BEN_TRACE_LINE(112);
  auto nav_pill = ui__ui_row(t, static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(113);
  ui__ui_set_bg(t, nav_pill, th.pill_bg);
  BEN_TRACE_LINE(114);
  ui__ui_set_radius(t, nav_pill, static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(115);
  auto can_back = (__ben_field_or_len(ctl.back_stack) > static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(116);
  auto can_fwd = (__ben_field_or_len(ctl.fwd_stack) > static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(117);
  auto can_up = (!core_fs__grove_parent_dir(ctl.current_path).empty());
  BEN_TRACE_LINE(118);
  auto b_bk = ui__ui_pill_button(t, ben::String("@icon:go-previous-symbolic"), static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), false, can_back, ben::String("nav:back"));
  BEN_TRACE_LINE(119);
  auto bkn = t.nodes[b_bk];
  BEN_TRACE_LINE(120);
  bkn.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(121);
  t.nodes.set(b_bk, bkn);
  BEN_TRACE_LINE(122);
  ui__ui_set_bg(t, b_bk, ui__color_none());
  BEN_TRACE_LINE(123);
  auto b_fw = ui__ui_pill_button(t, ben::String("@icon:go-next-symbolic"), static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), false, can_fwd, ben::String("nav:forward"));
  BEN_TRACE_LINE(124);
  auto fwn = t.nodes[b_fw];
  BEN_TRACE_LINE(125);
  fwn.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(126);
  t.nodes.set(b_fw, fwn);
  BEN_TRACE_LINE(127);
  ui__ui_set_bg(t, b_fw, ui__color_none());
  BEN_TRACE_LINE(128);
  auto b_up = ui__ui_pill_button(t, ben::String("@icon:go-up-symbolic"), static_cast<int64_t>(24LL), static_cast<int64_t>(22LL), false, can_up, ben::String("nav:up"));
  BEN_TRACE_LINE(129);
  auto upn = t.nodes[b_up];
  BEN_TRACE_LINE(130);
  upn.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(131);
  t.nodes.set(b_up, upn);
  BEN_TRACE_LINE(132);
  ui__ui_set_bg(t, b_up, ui__color_none());
  BEN_TRACE_LINE(133);
  ui__ui_append(t, nav_pill, b_bk);
  BEN_TRACE_LINE(134);
  ui__ui_append(t, nav_pill, b_fw);
  BEN_TRACE_LINE(135);
  ui__ui_append(t, nav_pill, b_up);
  BEN_TRACE_LINE(136);
  ui__ui_append(t, hdr, nav_pill);
  BEN_TRACE_LINE(138);
  ui__ui_append(t, hdr, ui_main_window___toolbar_icon_btn(t, ben::String("@icon:sidebar"), false, true, ben::String("sidebar:toggle"), th));
  BEN_TRACE_LINE(140);
  if (ctl.path_editing) {
    auto ptf = ui__ui_textfield(t, ctl.path_edit_text, ben::String("Enter folder path…"), true, ben::String("focus:path"), ben::String(""));
    auto ptn = t.nodes[ptf];
    ptn.fixed_h = static_cast<int64_t>(28LL);
    ptn.flex = static_cast<int64_t>(1LL);
    ptn.radius = static_cast<int64_t>(14LL);
    t.nodes.set(ptf, ptn);
    ui__ui_append(t, hdr, ptf);
  } else {
    auto path_pill = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(7LL), static_cast<int64_t>(28LL), static_cast<int64_t>(1LL));
    ui__ui_set_bg(t, path_pill, th.pill_bg);
    ui__ui_set_radius(t, path_pill, static_cast<int64_t>(14LL));
    ui__ui_set_action(t, path_pill, ben::String("focus:path"));
    auto pico = ui__ui_label(t, ben::String("@icon:document-open-folder-symbolic"), static_cast<int64_t>(15LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL));
    ui__ui_set_fg(t, pico, th.folder_blue);
    auto ptitle = ctl.listing.title;
    if (ptitle.empty()) {
      ptitle = ctl.current_path;
    }
    auto plbl = ui__ui_label(t, ptitle, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
    ui__ui_set_font(t, plbl, static_cast<int64_t>(13LL), true);
    ui__ui_set_fg(t, plbl, th.fg);
    ui__ui_append(t, path_pill, pico);
    ui__ui_append(t, path_pill, plbl);
    ui__ui_append(t, hdr, path_pill);
  }
  BEN_TRACE_LINE(165);
  auto vseg = ui__ui_row(t, static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(166);
  ui__ui_set_bg(t, vseg, th.pill_bg);
  BEN_TRACE_LINE(167);
  ui__ui_set_radius(t, vseg, static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(168);
  auto v1 = ui__ui_pill_button(t, ben::String("@icon:view-list-icons-symbolic|view-grid-symbolic"), static_cast<int64_t>(26LL), static_cast<int64_t>(22LL), false, true, ben::String("view:icons"));
  BEN_TRACE_LINE(169);
  auto v2 = ui__ui_pill_button(t, ben::String("@icon:view-list-details-symbolic|view-list-text-symbolic"), static_cast<int64_t>(26LL), static_cast<int64_t>(22LL), false, true, ben::String("view:list"));
  BEN_TRACE_LINE(170);
  auto v3 = ui__ui_pill_button(t, ben::String("@icon:view-file-columns-symbolic"), static_cast<int64_t>(26LL), static_cast<int64_t>(22LL), false, true, ben::String("view:columns"));
  BEN_TRACE_LINE(171);
  auto v4 = ui__ui_pill_button(t, ben::String("@icon:view-preview-symbolic|view-pages-single-symbolic"), static_cast<int64_t>(26LL), static_cast<int64_t>(22LL), false, true, ben::String("view:gallery"));
  BEN_TRACE_LINE(172);
  auto vn1 = t.nodes[v1];
  BEN_TRACE_LINE(173);
  vn1.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(174);
  vn1.radius = static_cast<int64_t>(11LL);
  BEN_TRACE_LINE(175);
  t.nodes.set(v1, vn1);
  BEN_TRACE_LINE(176);
  auto vn2 = t.nodes[v2];
  BEN_TRACE_LINE(177);
  vn2.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(178);
  vn2.radius = static_cast<int64_t>(11LL);
  BEN_TRACE_LINE(179);
  t.nodes.set(v2, vn2);
  BEN_TRACE_LINE(180);
  auto vn3 = t.nodes[v3];
  BEN_TRACE_LINE(181);
  vn3.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(182);
  vn3.radius = static_cast<int64_t>(11LL);
  BEN_TRACE_LINE(183);
  t.nodes.set(v3, vn3);
  BEN_TRACE_LINE(184);
  auto vn4 = t.nodes[v4];
  BEN_TRACE_LINE(185);
  vn4.padding = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(186);
  vn4.radius = static_cast<int64_t>(11LL);
  BEN_TRACE_LINE(187);
  t.nodes.set(v4, vn4);
  BEN_TRACE_LINE(188);
  if ((ctl.view_mode == ben::String("icons"))) {
    ui__ui_set_bg(t, v1, th.active_pill);
  } else {
    ui__ui_set_bg(t, v1, ui__color_none());
  }
  BEN_TRACE_LINE(192);
  if ((ctl.view_mode == ben::String("list"))) {
    ui__ui_set_bg(t, v2, th.active_pill);
  } else {
    ui__ui_set_bg(t, v2, ui__color_none());
  }
  BEN_TRACE_LINE(196);
  if ((ctl.view_mode == ben::String("columns"))) {
    ui__ui_set_bg(t, v3, th.active_pill);
  } else {
    ui__ui_set_bg(t, v3, ui__color_none());
  }
  BEN_TRACE_LINE(200);
  if ((ctl.view_mode == ben::String("gallery"))) {
    ui__ui_set_bg(t, v4, th.active_pill);
  } else {
    ui__ui_set_bg(t, v4, ui__color_none());
  }
  BEN_TRACE_LINE(204);
  ui__ui_set_fg(t, v1, th.fg);
  BEN_TRACE_LINE(205);
  ui__ui_set_fg(t, v2, th.fg);
  BEN_TRACE_LINE(206);
  ui__ui_set_fg(t, v3, th.fg);
  BEN_TRACE_LINE(207);
  ui__ui_set_fg(t, v4, th.fg);
  BEN_TRACE_LINE(208);
  ui__ui_append(t, vseg, v1);
  BEN_TRACE_LINE(209);
  ui__ui_append(t, vseg, v2);
  BEN_TRACE_LINE(210);
  ui__ui_append(t, vseg, v3);
  BEN_TRACE_LINE(211);
  ui__ui_append(t, vseg, v4);
  BEN_TRACE_LINE(212);
  ui__ui_append(t, hdr, vseg);
  BEN_TRACE_LINE(214);
  ui__ui_append(t, hdr, ui_main_window___toolbar_icon_btn(t, ben::String("@icon:view-sort-ascending-symbolic|view-sort-symbolic"), (ctl.open_menu == ben::String("sort")), true, ben::String("menu:sort"), th));
  BEN_TRACE_LINE(215);
  ui__ui_append(t, hdr, ui_main_window___toolbar_icon_btn(t, ben::String("@icon:view-split-left-right-symbolic|view-dual-symbolic"), ctl.split_open, true, ben::String("split:toggle"), th));
  BEN_TRACE_LINE(216);
  ui__ui_append(t, hdr, ui_main_window___toolbar_icon_btn(t, ben::String("@icon:checkbox-checked-symbolic"), ctl.selection_mode, true, ben::String("selection:toggle"), th));
  BEN_TRACE_LINE(217);
  ui__ui_append(t, hdr, ui_main_window___toolbar_icon_btn(t, ben::String("@icon:menu"), (ctl.open_menu == ben::String("app")), true, ben::String("menu:app"), th));
  BEN_TRACE_LINE(219);
  auto srch_pill = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(7LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(220);
  auto spn = t.nodes[srch_pill];
  BEN_TRACE_LINE(221);
  spn.fixed_w = static_cast<int64_t>(156LL);
  BEN_TRACE_LINE(222);
  t.nodes.set(srch_pill, spn);
  BEN_TRACE_LINE(223);
  ui__ui_set_bg(t, srch_pill, th.pill_bg);
  BEN_TRACE_LINE(224);
  ui__ui_set_radius(t, srch_pill, static_cast<int64_t>(14LL));
  BEN_TRACE_LINE(225);
  ui__ui_set_action(t, srch_pill, ben::String("focus:search"));
  BEN_TRACE_LINE(226);
  if ((ctl.text_focus == ben::String("search"))) {
    ui__ui_set_border(t, srch_pill, th.accent);
  }
  BEN_TRACE_LINE(228);
  auto sico = ui__ui_label(t, ben::String("@icon:edit-find-symbolic"), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(229);
  ui__ui_set_fg(t, sico, th.fg_dim);
  BEN_TRACE_LINE(230);
  auto sl_txt = ben::String("Search");
  BEN_TRACE_LINE(231);
  auto sl_fg = th.fg_dim;
  BEN_TRACE_LINE(232);
  if ((!ctl.search_query.empty())) {
    sl_txt = ctl.search_query;
    sl_fg = th.fg;
  }
  BEN_TRACE_LINE(235);
  auto slbl = ui__ui_label(t, sl_txt, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(236);
  ui__ui_set_font(t, slbl, static_cast<int64_t>(13LL), false);
  BEN_TRACE_LINE(237);
  ui__ui_set_fg(t, slbl, sl_fg);
  BEN_TRACE_LINE(238);
  ui__ui_append(t, srch_pill, sico);
  BEN_TRACE_LINE(239);
  ui__ui_append(t, srch_pill, slbl);
  BEN_TRACE_LINE(240);
  ui__ui_append(t, hdr, srch_pill);
  BEN_TRACE_LINE(242);
  auto chrome = ui__ui_chrome_buttons(t);
  BEN_TRACE_LINE(243);
  ui__ui_append(t, hdr, chrome);
  BEN_TRACE_LINE(244);
  return hdr;
}

int64_t ui_main_window___build_sheet_overlay(UiTree& t, const GroveController& ctl, const GroveTheme& th) {
  BEN_TRACE_FN("ui_main_window___build_sheet_overlay", "src/ui_main_window.ben", 246);
  BEN_TRACE_LINE(247);
  auto sh = ui__ui_add_node(t, ben::String("sheet"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(248);
  int64_t content = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(249);
  if ((ctl.active_sheet == ben::String("quicklook"))) {
    content = ui_quicklook__grove_quicklook_sheet(t, ctl, th);
  } else {
    if ((ctl.active_sheet == ben::String("markup"))) {
      content = ui_markup__grove_markup_sheet(t, ctl, th);
    } else {
      if ((ctl.active_sheet == ben::String("info"))) {
        content = ui_infowindow__grove_info_window(t, ctl, th);
      } else {
        if ((ctl.active_sheet == ben::String("view_options"))) {
          content = ui_viewoptions__grove_view_options_sheet(t, ctl, th);
        } else {
          if ((ctl.active_sheet == ben::String("batch_rename"))) {
            content = ui_batchrename__grove_batch_rename_sheet(t, ctl, th);
          } else {
            if ((ctl.active_sheet == ben::String("conflict"))) {
              content = ui_conflictdialog__grove_conflict_dialog(t, ctl, th);
            } else {
              if ((ctl.active_sheet == ben::String("open_with"))) {
                content = ui_openwithsheet__grove_open_with_sheet(t, ctl, th);
              } else {
                if ((ctl.active_sheet == ben::String("share"))) {
                  content = ui_sharesheet__grove_share_sheet(t, ctl, th);
                } else {
                  if ((ctl.active_sheet == ben::String("burn"))) {
                    content = ui_burnsheet__grove_burn_sheet(t, ctl, th);
                  } else {
                    if ((ctl.active_sheet == ben::String("diff"))) {
                      content = ui_diffview__grove_diff_view(t, ctl, th);
                    } else {
                      if ((ctl.active_sheet == ben::String("git"))) {
                        content = ui_gitwindow__grove_git_window(t, ctl, th);
                      } else {
                        if ((ctl.active_sheet == ben::String("versions"))) {
                          content = ui_versionssheet__grove_versions_sheet(t, ctl, th);
                        } else {
                          if ((ctl.active_sheet == ben::String("subvolume"))) {
                            content = ui_subvolumesheet__grove_subvolume_sheet(t, ctl, th);
                          } else {
                            if ((ctl.active_sheet == ben::String("settings"))) {
                              content = ui_settingswindow__grove_settings_window(t, ctl, th);
                            } else {
                              if ((ctl.active_sheet == ben::String("shortcuts"))) {
                                content = ui_shortcutspage__grove_shortcuts_page(t, ctl, th);
                              } else {
                                if ((ctl.active_sheet == ben::String("toolbar"))) {
                                  content = ui_toolbarsheet__grove_toolbar_sheet(t, ctl, th);
                                } else {
                                  if ((ctl.active_sheet == ben::String("help"))) {
                                    content = ui_helpwindow__grove_help_window(t, ctl, th);
                                  } else {
                                    if ((ctl.active_sheet == ben::String("welcome"))) {
                                      content = ui_welcome__grove_welcome_sheet(t, ctl, th);
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(285);
  if ((content >= static_cast<int64_t>(0LL))) {
    ui__ui_append(t, sh, content);
  }
  BEN_TRACE_LINE(287);
  return sh;
}

int64_t ui_main_window___glass_menu_item(UiTree& t, const ben::String& text, const ben::String& shortcut, bool checked, const ben::String& action, const GroveTheme& th) {
  BEN_TRACE_FN("ui_main_window___glass_menu_item", "src/ui_main_window.ben", 289);
  BEN_TRACE_LINE(290);
  auto row = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(291);
  ui__ui_set_radius(t, row, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(292);
  ui__ui_set_action(t, row, action);
  BEN_TRACE_LINE(293);
  auto mark = ben::String(" ");
  BEN_TRACE_LINE(294);
  if (checked) {
    mark = ben::String("✓");
  }
  BEN_TRACE_LINE(296);
  auto mk = ui__ui_label(t, mark, static_cast<int64_t>(14LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(297);
  ui__ui_set_font(t, mk, static_cast<int64_t>(12LL), true);
  BEN_TRACE_LINE(298);
  ui__ui_set_fg(t, mk, th.accent);
  BEN_TRACE_LINE(299);
  auto lbl = ui__ui_label(t, text, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(300);
  ui__ui_set_font(t, lbl, static_cast<int64_t>(12LL), false);
  BEN_TRACE_LINE(301);
  ui__ui_set_fg(t, lbl, th.fg);
  BEN_TRACE_LINE(302);
  ui__ui_append(t, row, mk);
  BEN_TRACE_LINE(303);
  ui__ui_append(t, row, lbl);
  BEN_TRACE_LINE(304);
  if ((!shortcut.empty())) {
    auto sc = ui__ui_label(t, shortcut, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL));
    ui__ui_set_font(t, sc, static_cast<int64_t>(11LL), false);
    ui__ui_set_fg(t, sc, th.fg_dim);
    ui__ui_set_align(t, sc, static_cast<int64_t>(2LL));
    ui__ui_append(t, row, sc);
  }
  BEN_TRACE_LINE(310);
  return row;
}

int64_t ui_main_window___build_menu_overlay(UiTree& t, const GroveController& ctl, int64_t win_w, const GroveTheme& th) {
  BEN_TRACE_FN("ui_main_window___build_menu_overlay", "src/ui_main_window.ben", 312);
  BEN_TRACE_LINE(313);
  auto px = (win_w - static_cast<int64_t>(280LL));
  BEN_TRACE_LINE(314);
  int64_t pw = static_cast<int64_t>(246LL);
  BEN_TRACE_LINE(315);
  if ((ctl.open_menu == ben::String("sort"))) {
    px = (win_w - static_cast<int64_t>(430LL));
    pw = static_cast<int64_t>(220LL);
  }
  BEN_TRACE_LINE(318);
  auto pop = ui__ui_add_node(t, ben::String("popup"), ben::String(""), pw, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), px, static_cast<int64_t>(48LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(319);
  ui__ui_set_action(t, pop, ben::String("menu:close"));
  BEN_TRACE_LINE(320);
  auto card = ui__ui_card(t, static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL));
  BEN_TRACE_LINE(321);
  auto cn = t.nodes[card];
  BEN_TRACE_LINE(322);
  cn.fixed_w = pw;
  BEN_TRACE_LINE(323);
  t.nodes.set(card, cn);
  BEN_TRACE_LINE(324);
  ui__ui_set_bg(t, card, th.glass_bg);
  BEN_TRACE_LINE(325);
  ui__ui_set_border(t, card, th.glass_border);
  BEN_TRACE_LINE(327);
  if ((ctl.open_menu == ben::String("sort"))) {
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Name"), ben::String(""), (ctl.sort_key == ben::String("name")), ben::String("sort:name"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Kind"), ben::String(""), (ctl.sort_key == ben::String("kind")), ben::String("sort:kind"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Date Modified"), ben::String(""), (ctl.sort_key == ben::String("modified")), ben::String("sort:modified"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Size"), ben::String(""), (ctl.sort_key == ben::String("size")), ben::String("sort:size"), th));
    auto s1 = ui__ui_divider(t, false);
    ui__ui_set_bg(t, s1, th.divider);
    ui__ui_append(t, card, s1);
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Descending"), ben::String(""), ctl.descending, ben::String("sort:desc"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Folders First"), ben::String(""), ctl.folders_first, ben::String("sort:folders_first"), th));
  } else {
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("New Tab"), ben::String("Ctrl+T"), false, ben::String("tab:new"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("New Folder"), ben::String("Ctrl+Shift+N"), false, ben::String("op:new_folder"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("New File"), ben::String(""), false, ben::String("op:new_file"), th));
    auto s1 = ui__ui_divider(t, false);
    ui__ui_set_bg(t, s1, th.divider);
    ui__ui_append(t, card, s1);
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Quick Look"), ben::String("Space"), false, ben::String("sheet:quicklook"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Get Info"), ben::String("Ctrl+I"), false, ben::String("sheet:info"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Information Panel"), ben::String("F11"), ctl.info_panel_open, ben::String("panel:info"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Terminal Panel"), ben::String("F4"), ctl.terminal_panel_open, ben::String("panel:terminal"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Filter Bar"), ben::String("Ctrl+I"), ctl.filter_open, ben::String("filter:toggle"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Show Hidden Files"), ben::String("Ctrl+H"), ctl.show_hidden, ben::String("hidden:toggle"), th));
    auto s2 = ui__ui_divider(t, false);
    ui__ui_set_bg(t, s2, th.divider);
    ui__ui_append(t, card, s2);
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Batch Rename…"), ben::String(""), false, ben::String("sheet:batch_rename"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Git Status…"), ben::String(""), false, ben::String("sheet:git"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Btrfs Subvolumes…"), ben::String(""), false, ben::String("sheet:subvolume"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Burn to Disc…"), ben::String(""), false, ben::String("sheet:burn"), th));
    auto s3 = ui__ui_divider(t, false);
    ui__ui_set_bg(t, s3, th.divider);
    ui__ui_append(t, card, s3);
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Disk Utility…"), ben::String(""), false, ben::String("companion:disk_utility"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Disk Usage…"), ben::String(""), false, ben::String("companion:disk_usage"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Grove Archiver…"), ben::String(""), false, ben::String("companion:archiver"), th));
    auto s4 = ui__ui_divider(t, false);
    ui__ui_set_bg(t, s4, th.divider);
    ui__ui_append(t, card, s4);
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("View Options…"), ben::String("Ctrl+J"), false, ben::String("sheet:view_options"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Settings…"), ben::String("Ctrl+,"), false, ben::String("sheet:settings"), th));
    ui__ui_append(t, card, ui_main_window___glass_menu_item(t, ben::String("Help & Shortcuts"), ben::String("F1"), false, ben::String("sheet:help"), th));
  }
  BEN_TRACE_LINE(370);
  ui__ui_append(t, pop, card);
  BEN_TRACE_LINE(371);
  return pop;
}

GroveIds ui_main_window__qml_grove_window(const GroveController& ctl, int64_t win_w, int64_t win_h, int64_t scroll_y) {
  BEN_TRACE_FN("ui_main_window__qml_grove_window", "src/ui_main_window.ben", 373);
  BEN_TRACE_LINE(374);
  auto th = ui_theme__grove_theme(ctl.is_dark);
  BEN_TRACE_LINE(375);
  auto ui_th = ui__hearth_dark();
  BEN_TRACE_LINE(376);
  if ((!ctl.is_dark)) {
    ui_th = ui__hearth_light();
  }
  BEN_TRACE_LINE(378);
  auto t = ui__ui_tree_new(ui_th);
  BEN_TRACE_LINE(380);
  auto root = ui__ui_column(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(381);
  ui__ui_set_bg(t, root, th.bg);
  BEN_TRACE_LINE(383);
  int64_t main_scroll = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(385);
  if ((ctl.companion_mode == ben::String("preview"))) {
    ui__ui_append(t, root, ui_previewwindow__grove_preview_window(t, ctl, th));
  } else {
    if ((ctl.companion_mode == ben::String("player"))) {
      ui__ui_append(t, root, ui_playerwindow__grove_player_window(t, ctl, th));
    } else {
      if ((ctl.companion_mode == ben::String("archiver"))) {
        ui__ui_append(t, root, ui_archivewindow__grove_archive_window(t, ctl, th));
      } else {
        if ((ctl.companion_mode == ben::String("disk_utility"))) {
          ui__ui_append(t, root, ui_diskutilitywindow__grove_disk_utility_window(t, ctl, th));
        } else {
          if ((ctl.companion_mode == ben::String("disk_usage"))) {
            ui__ui_append(t, root, ui_diskusagewindow__grove_disk_usage_window(t, ctl, th));
          } else {
            ui__ui_append(t, root, ui_main_window___build_toolbar(t, ctl, th));
            if ((__ben_field_or_len(ctl.tabs) > static_cast<int64_t>(1LL))) {
              ui__ui_append(t, root, ui_tabstrip__grove_tab_strip(t, ctl, th));
            }
            if (((ctl.filter_open || ctl.search_active) || (ctl.text_focus == ben::String("search")))) {
              ui__ui_append(t, root, ui_searchchip__grove_search_chips_bar(t, ctl, th));
            }
            auto body = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
            if (ctl.sidebar_open) {
              auto sb = ui_sidebar__qml_grove_sidebar(t, ctl, th);
              ui__ui_append(t, body, sb);
            }
            auto right_col = ui__ui_column(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
            if (ctl.selection_mode) {
              ui__ui_append(t, right_col, ui_selectcheck__grove_select_bar(t, ctl, th));
            }
            auto content_row = ui__ui_row(t, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
            auto pane_wrap = ui__ui_column(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
            if ((ctl.view_mode == ben::String("icons"))) {
              main_scroll = ui_icongrid__grove_icon_grid(t, ctl, ctl.listing, ctl.selected_path, scroll_y, th);
              ui__ui_append(t, pane_wrap, main_scroll);
            } else {
              if ((ctl.view_mode == ben::String("list"))) {
                auto dl = ui_detaillist__grove_detail_list(t, ctl, ctl.listing, ctl.selected_path, scroll_y, th);
                main_scroll = dl;
                ui__ui_append(t, pane_wrap, dl);
              } else {
                if ((ctl.view_mode == ben::String("gallery"))) {
                  auto gv = ui_gallery__grove_gallery_view(t, ctl, ctl.listing, ctl.selected_path, th);
                  ui__ui_append(t, pane_wrap, gv);
                } else {
                  auto cols = ui__ui_row(t, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
                  auto c1_sv = ui_main_window__grove_column_list(t, ctl.listing, ctl.selected_path, scroll_y, static_cast<int64_t>(260LL), ben::String("sel:"), th);
                  main_scroll = c1_sv;
                  ui__ui_append(t, cols, c1_sv);
                  auto d1 = ui__ui_divider(t, true);
                  ui__ui_set_bg(t, d1, th.divider);
                  ui__ui_append(t, cols, d1);
                  if (ctl.has_col2) {
                    auto c2_sv = ui_main_window__grove_column_list(t, ctl.col2_listing, ctl.col3_selected, static_cast<int64_t>(0LL), static_cast<int64_t>(260LL), ben::String("sel2:"), th);
                    ui__ui_append(t, cols, c2_sv);
                    auto d2 = ui__ui_divider(t, true);
                    ui__ui_set_bg(t, d2, th.divider);
                    ui__ui_append(t, cols, d2);
                  }
                  if (ctl.has_col3) {
                    auto c3_sv = ui_main_window__grove_column_list(t, ctl.col3_listing, ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(240LL), ben::String("sel2:"), th);
                    ui__ui_append(t, cols, c3_sv);
                    auto d3 = ui__ui_divider(t, true);
                    ui__ui_set_bg(t, d3, th.divider);
                    ui__ui_append(t, cols, d3);
                  }
                  ui__ui_append(t, cols, ui__ui_spacer(t, static_cast<int64_t>(1LL)));
                  ui__ui_append(t, pane_wrap, cols);
                }
              }
            }
            if (ctl.split_open) {
              auto sdiv_v = ui__ui_divider(t, true);
              ui__ui_set_bg(t, sdiv_v, th.divider);
              ui__ui_append(t, content_row, pane_wrap);
              ui__ui_append(t, content_row, sdiv_v);
              auto sp_sv = ui_main_window__grove_column_list(t, ctl.split_listing, ctl.split_selected, static_cast<int64_t>(0LL), static_cast<int64_t>(260LL), ben::String("sel:"), th);
              auto spn = t.nodes[sp_sv];
              spn.flex = static_cast<int64_t>(1LL);
              t.nodes.set(sp_sv, spn);
              ui__ui_append(t, content_row, sp_sv);
            } else {
              ui__ui_append(t, content_row, pane_wrap);
            }
            if (ctl.info_panel_open) {
              ui__ui_append(t, content_row, ui_previewpanel__grove_preview_panel(t, ctl, th));
            }
            ui__ui_append(t, right_col, content_row);
            if (ctl.bottom_preview_open) {
              ui__ui_append(t, right_col, ui_bottompreview__grove_bottom_preview(t, ctl, th));
            }
            if (ctl.terminal_panel_open) {
              ui__ui_append(t, right_col, ui_terminalpanel__grove_terminal_panel(t, ctl, th));
            }
            if ((ctl.companion_mode == ben::String("file_chooser"))) {
              ui__ui_append(t, right_col, ui_filechooser__grove_file_chooser_bar(t, ctl, th));
            }
            auto sdiv = ui__ui_divider(t, false);
            ui__ui_set_bg(t, sdiv, th.divider);
            ui__ui_append(t, right_col, sdiv);
            auto sbar = ui__ui_row(t, static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
            auto stxt = (ben::to_str(ctl.listing.folder_count) + ben::String(" folders, ") + ben::to_str(ctl.listing.file_count) + ben::String(" files"));
            if ((!ctl.listing.free_text.empty())) {
              stxt = (ben::to_str(stxt) + ben::String(", ") + ben::to_str(ctl.listing.free_text));
            }
            auto sl = ui__ui_label(t, stxt, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL));
            ui__ui_set_font(t, sl, static_cast<int64_t>(11LL), false);
            ui__ui_set_fg(t, sl, th.fg_muted);
            ui__ui_append(t, sbar, sl);
            if ((ctl.view_mode == ben::String("icons"))) {
              ui__ui_append(t, sbar, ui__ui_pill_button(t, ben::String("−"), static_cast<int64_t>(22LL), static_cast<int64_t>(18LL), false, true, ben::String("zoom:out")));
              ui__ui_append(t, sbar, ui__ui_pill_button(t, ben::String("+"), static_cast<int64_t>(22LL), static_cast<int64_t>(18LL), false, true, ben::String("zoom:in")));
            }
            ui__ui_append(t, right_col, sbar);
            ui__ui_append(t, body, right_col);
            ui__ui_append(t, root, body);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(496);
  if ((!ctl.toast_msg.empty())) {
    auto tb = ui__ui_toast(t, ctl.toast_msg);
    ui__ui_set_action(t, tb, ben::String("toast:clear"));
    ui__ui_append(t, root, tb);
  }
  BEN_TRACE_LINE(501);
  if ((!ctl.active_sheet.empty())) {
    ui__ui_append(t, root, ui_main_window___build_sheet_overlay(t, ctl, th));
  }
  BEN_TRACE_LINE(504);
  if ((!ctl.open_menu.empty())) {
    auto m_id = ui_main_window___build_menu_overlay(t, ctl, win_w, th);
    ui__ui_append(t, root, m_id);
  }
  BEN_TRACE_LINE(508);
  ui__ui_layout(t, root, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, win_h);
  BEN_TRACE_LINE(509);
  return GroveIds{ben::move(t), main_scroll};
}

