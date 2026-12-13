#include "ben_common.hpp"

ben::String cli__grove_usage_text() {
  BEN_TRACE_FN("cli__grove_usage_text", "src/cli.ben", 24);
  BEN_TRACE_LINE(25);
  return ben::String("grove [--new-window] [--select] [--play] [PATH|URI ...]\n\nA Finder-style file manager. Press F1 in a window for help and shortcuts.\n--play opens the files in Grove Player.\n--preview opens PDFs and pictures in Grove Preview.\n--print opens them in Grove Preview's Print sheet.\n--disk-utility opens Grove Disk Utility (partitions, formatting).\n\nGrove Archiver:\n  --archive [ARCHIVE ...]   browse archives (7-Zip-style window)\n  --extract-here ARCHIVE    extract next to it\n  --extract-to ARCHIVE      pick where and how to extract\n  --compress PATH ...       Add to Archive (format, level, password, volumes)\n  --test-archive ARCHIVE    check an archive for damage");
}

ben::String cli___abs_path(const ben::String& raw) {
  BEN_TRACE_FN("cli___abs_path", "src/cli.ben", 27);
  BEN_TRACE_LINE(28);
  auto p = core_fs__grove_path_from_uri(raw);
  BEN_TRACE_LINE(29);
  if (ben::str_starts_with(p, ben::String("/"))) {
    return p;
  }
  BEN_TRACE_LINE(31);
  auto cwd = ben::or_else(env__current_dir(), ben::String("/home/ben"));
  BEN_TRACE_LINE(32);
  if ((cwd == ben::String("/"))) {
    return (ben::String("/") + ben::to_str(p));
  }
  BEN_TRACE_LINE(34);
  return (ben::to_str(cwd) + ben::String("/") + ben::to_str(p));
}

CliParse cli__grove_parse_cli(const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("cli__grove_parse_cli", "src/cli.ben", 36);
  BEN_TRACE_LINE(37);
  if (((__ben_field_or_len(args) > static_cast<int64_t>(1LL)) && (ben::get_idx<1>(args) == ben::String("--root-helper")))) {
    ben::Array<ben::String> sub;
    int64_t k = static_cast<int64_t>(2LL);
    while ((k < __ben_field_or_len(args))) {
      sub.push_back(args[k]);
      k += static_cast<int64_t>(1LL);
    }
    auto rc = core_ops__grove_root_helper_run(sub);
    return CliParse{true, ben::move(rc), ben::String("roothelper"), {}, false, false, false, false, ben::String("")};
  }
  BEN_TRACE_LINE(49);
  auto action = ben::String("folders");
  BEN_TRACE_LINE(50);
  ben::Array<ben::String> paths;
  BEN_TRACE_LINE(51);
  auto new_window = false;
  BEN_TRACE_LINE(52);
  auto print_mode = false;
  BEN_TRACE_LINE(53);
  auto service_mode = false;
  BEN_TRACE_LINE(54);
  auto portal_mode = false;
  BEN_TRACE_LINE(55);
  auto shot_path = ben::String("");
  BEN_TRACE_LINE(56);
  int64_t i = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(57);
  while ((i < __ben_field_or_len(args))) {
    auto a = args[i];
    if (((a == ben::String("--help")) || (a == ben::String("-h")))) {
      ben::print(cli__grove_usage_text());
      return CliParse{true, static_cast<int64_t>(0LL), ben::String("help"), {}, false, false, false, false, ben::String("")};
    } else {
      if (((a == ben::String("--version")) || (a == ben::String("-V")))) {
        ben::print(ben::String("grove 0.1.0"));
        return CliParse{true, static_cast<int64_t>(0LL), ben::String("version"), {}, false, false, false, false, ben::String("")};
      } else {
        if (((a == ben::String("--new-window")) || (a == ben::String("-n")))) {
          new_window = true;
        } else {
          if (((a == ben::String("--select")) || (a == ben::String("-s")))) {
            action = ben::String("items");
          } else {
            if (((a == ben::String("--play")) || (a == ben::String("-p")))) {
              action = ben::String("play");
            } else {
              if ((a == ben::String("--print"))) {
                action = ben::String("preview");
                print_mode = true;
              } else {
                if (((a == ben::String("--preview")) || (a == ben::String("-P")))) {
                  action = ben::String("preview");
                } else {
                  if (((a == ben::String("--archive")) || (a == ben::String("-a")))) {
                    action = ben::String("archive");
                  } else {
                    if ((a == ben::String("--extract-here"))) {
                      action = ben::String("extracthere");
                    } else {
                      if ((a == ben::String("--extract-to"))) {
                        action = ben::String("extractto");
                      } else {
                        if ((a == ben::String("--compress"))) {
                          action = ben::String("compress");
                        } else {
                          if ((a == ben::String("--test-archive"))) {
                            action = ben::String("testarchive");
                          } else {
                            if ((a == ben::String("--disk-utility"))) {
                              action = ben::String("diskutility");
                            } else {
                              if ((a == ben::String("--service"))) {
                                service_mode = true;
                                action = ben::String("service");
                              } else {
                                if ((a == ben::String("--portal"))) {
                                  portal_mode = true;
                                  action = ben::String("portal");
                                } else {
                                  if (((a == ben::String("--screenshot")) && ((i + static_cast<int64_t>(1LL)) < __ben_field_or_len(args)))) {
                                    i += static_cast<int64_t>(1LL);
                                    shot_path = cli___abs_path(args[i]);
                                    env__set_env(ben::String("BENUI_SCREENSHOT"), shot_path);
                                  } else {
                                    if (ben::str_starts_with(a, ben::String("--"))) {
                                      auto _ignored = static_cast<int64_t>(0LL);
                                    } else {
                                      if ((((action == ben::String("play")) && ben::contains_any(a, ben::String("://"))) && (!ben::str_starts_with(a, ben::String("file://"))))) {
                                        paths.push_back(a);
                                      } else {
                                        paths.push_back(cli___abs_path(a));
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
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(113);
  return CliParse{false, static_cast<int64_t>(0LL), ben::move(action), ben::move(paths), new_window, print_mode, service_mode, portal_mode, ben::move(shot_path)};
}

void cli__grove_apply_cli(GroveController& ctl, const CliParse& cli) {
  BEN_TRACE_FN("cli__grove_apply_cli", "src/cli.ben", 125);
  BEN_TRACE_LINE(126);
  if ((((((cli.action == ben::String("archive")) || (cli.action == ben::String("extracthere"))) || (cli.action == ben::String("extractto"))) || (cli.action == ben::String("compress"))) || (cli.action == ben::String("testarchive")))) {
    auto tgt = ben::String("");
    if ((__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL))) {
      tgt = ben::get_idx<0>(cli.paths);
    }
    controller__grove_open_companion(ctl, ben::String("archiver"), tgt);
    return;
  }
  BEN_TRACE_LINE(132);
  if ((cli.action == ben::String("preview"))) {
    auto tgt = ben::String("");
    if ((__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL))) {
      tgt = ben::get_idx<0>(cli.paths);
    }
    controller__grove_open_companion(ctl, ben::String("preview"), tgt);
    return;
  }
  BEN_TRACE_LINE(138);
  if ((cli.action == ben::String("play"))) {
    auto tgt = ben::String("");
    if ((__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL))) {
      tgt = ben::get_idx<0>(cli.paths);
    }
    controller__grove_open_companion(ctl, ben::String("player"), tgt);
    return;
  }
  BEN_TRACE_LINE(144);
  if ((cli.action == ben::String("diskutility"))) {
    controller__grove_open_companion(ctl, ben::String("disk_utility"), ben::String(""));
    return;
  }
  BEN_TRACE_LINE(147);
  if (cli.portal_mode) {
    controller__grove_open_companion(ctl, ben::String("file_chooser"), ctl.current_path);
    return;
  }
  BEN_TRACE_LINE(150);
  if ((__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL))) {
    auto p = ben::get_idx<0>(cli.paths);
    if (core_fs__grove_is_dir(p)) {
      controller__grove_navigate_no_hist(ctl, p);
    } else {
      if (fs__path_exists(p)) {
        auto par = core_fs__grove_parent_dir(p);
        if ((!par.empty())) {
          controller__grove_navigate_no_hist(ctl, par);
        }
        controller__grove_select_item(ctl, p);
      }
    }
  }
  BEN_TRACE_LINE(159);
  auto gt = ben::or_else(env__get_env(ben::String("GROVE_TEST")), ben::String(""));
  BEN_TRACE_LINE(160);
  if ((!gt.empty())) {
    { auto __ben_iter = ben::str_split(gt, ben::String(";"));
    for (const auto& step : __ben_iter) {
      auto s = step.trim();
      if (ben::str_starts_with(s, ben::String("view="))) {
        ctl.view_mode = ben::ben_slice(s, static_cast<int64_t>(5LL), static_cast<int64_t>(s.size()));
        controller__grove_refresh_listing(ctl);
      } else {
        if (ben::str_starts_with(s, ben::String("menu="))) {
          ctl.open_menu = ben::ben_slice(s, static_cast<int64_t>(5LL), static_cast<int64_t>(s.size()));
        } else {
          if (ben::str_starts_with(s, ben::String("sheet="))) {
            auto sh = ben::ben_slice(s, static_cast<int64_t>(6LL), static_cast<int64_t>(s.size()));
            ctl.active_sheet = sh;
            if (((((sh == ben::String("quicklook")) || (sh == ben::String("info"))) || (sh == ben::String("markup"))) && (!ctl.selected_path.empty()))) {
              ctl.preview_info = core_previews__grove_inspect_file(ctl.selected_path, true);
              ctl.preview_lines = core_previews__grove_read_text_lines(ctl.selected_path, static_cast<int64_t>(80LL));
            }
          } else {
            if ((s == ben::String("split"))) {
              ctl.split_open = true;
              ctl.split_path = ctl.current_path;
              ctl.split_listing = core_fs__grove_read_dir_opts(ctl.split_path, ctl.show_hidden, ctl.sort_key, ctl.descending, ctl.folders_first, false);
            } else {
              if ((s == ben::String("terminal"))) {
                ctl.terminal_panel_open = true;
              } else {
                if ((s == ben::String("info"))) {
                  ctl.info_panel_open = true;
                }
              }
            }
          }
        }
      }
    } }
  }
  BEN_TRACE_LINE(182);
  ben::Unit{};
}

int64_t cli__grove_run_headless(const GroveController& ctl, const CliParse& cli) {
  BEN_TRACE_FN("cli__grove_run_headless", "src/cli.ben", 184);
  BEN_TRACE_LINE(185);
  if ((cli.action == ben::String("archive"))) {
    if ((__ben_field_or_len(cli.paths) == static_cast<int64_t>(0LL))) {
      ben::print(ben::String("grove-ben: archive browser ready"));
      return static_cast<int64_t>(0LL);
    }
    auto p = ben::get_idx<0>(cli.paths);
    if (core_fs__grove_is_dir(p)) {
      ben::print((ben::String("grove-ben: archive mode on directory ") + ben::to_str(p)));
      return static_cast<int64_t>(0LL);
    }
    auto res = core_archives__grove_archive_list(p);
    ben::print((ben::String("grove-ben: archive ") + ben::to_str(__ben_field_or_msg(res))));
    if (res.ok) {
      return static_cast<int64_t>(0LL);
    }
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(198);
  if (((cli.action == ben::String("extracthere")) && (__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL)))) {
    auto p = ben::get_idx<0>(cli.paths);
    auto dest = core_fs__grove_parent_dir(p);
    auto res = core_archives__grove_archive_extract(p, dest);
    ben::print((ben::String("grove-ben: archive ") + ben::to_str(__ben_field_or_msg(res))));
    if (res.ok) {
      return static_cast<int64_t>(0LL);
    }
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(206);
  if (((cli.action == ben::String("extractto")) && (__ben_field_or_len(cli.paths) >= static_cast<int64_t>(2LL)))) {
    auto res = core_archives__grove_archive_extract(ben::get_idx<0>(cli.paths), ben::get_idx<1>(cli.paths));
    ben::print((ben::String("grove-ben: archive ") + ben::to_str(__ben_field_or_msg(res))));
    if (res.ok) {
      return static_cast<int64_t>(0LL);
    }
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(212);
  if (((cli.action == ben::String("compress")) && (__ben_field_or_len(cli.paths) >= static_cast<int64_t>(2LL)))) {
    auto out_arc = ben::get_idx<0>(cli.paths);
    ben::Array<ben::String> srcs;
    int64_t idx = static_cast<int64_t>(1LL);
    while ((idx < __ben_field_or_len(cli.paths))) {
      srcs.push_back(cli.paths[idx]);
      idx += static_cast<int64_t>(1LL);
    }
    auto res = core_archives__grove_archive_compress(srcs, out_arc);
    ben::print((ben::String("grove-ben: archive ") + ben::to_str(__ben_field_or_msg(res))));
    if (res.ok) {
      return static_cast<int64_t>(0LL);
    }
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(224);
  if (((cli.action == ben::String("testarchive")) && (__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL)))) {
    auto res = core_archives__grove_archive_test(ben::get_idx<0>(cli.paths));
    ben::print((ben::String("grove-ben: archive ") + ben::to_str(__ben_field_or_msg(res))));
    if (res.ok) {
      return static_cast<int64_t>(0LL);
    }
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(230);
  if ((cli.action == ben::String("preview"))) {
    auto tgt = ctl.current_path;
    if ((__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL))) {
      tgt = ben::get_idx<0>(cli.paths);
    }
    auto info = core_previews__grove_inspect_file(tgt, false);
    if (cli.print_mode) {
      ben::print((ben::String("grove-ben: preview print ") + ben::to_str(tgt) + ben::String(" (") + ben::to_str(info.kind) + ben::String(", ") + ben::to_str(info.size_str) + ben::String(")")));
    } else {
      ben::print((ben::String("grove-ben: preview ") + ben::to_str(tgt) + ben::String(" (") + ben::to_str(info.kind) + ben::String(", ") + ben::to_str(info.size_str) + ben::String(")")));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(240);
  if ((cli.action == ben::String("play"))) {
    auto tgt = ben::String("");
    if ((__ben_field_or_len(cli.paths) > static_cast<int64_t>(0LL))) {
      tgt = ben::get_idx<0>(cli.paths);
    }
    ben::print((ben::String("grove-ben: player ") + ben::to_str(tgt)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(246);
  if ((cli.action == ben::String("diskutility"))) {
    auto disks = core_disks__grove_list_disks();
    ben::print((ben::String("grove-ben: disk-utility (") + ben::to_str(__ben_field_or_len(disks)) + ben::String(" disks)")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(250);
  if (cli.service_mode) {
    ben::print(ben::String("grove-ben: D-Bus FileManager1 service mode"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(253);
  if (cli.portal_mode) {
    ben::print(ben::String("grove-ben: xdg-desktop-portal FileChooser mode"));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(256);
  if (((cli.action == ben::String("items")) && (!ctl.selected_path.empty()))) {
    ben::print((ben::String("grove-ben: ") + ben::to_str(ctl.current_path) + ben::String(" selected=") + ben::to_str(ctl.selected_path) + ben::String(" (") + ben::to_str(ctl.listing.folder_count) + ben::String(" folders, ") + ben::to_str(ctl.listing.file_count) + ben::String(" files)")));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(259);
  ben::print((ben::String("grove-ben: ") + ben::to_str(ctl.current_path) + ben::String(" (") + ben::to_str(ctl.listing.folder_count) + ben::String(" folders, ") + ben::to_str(ctl.listing.file_count) + ben::String(" files)")));
  BEN_TRACE_LINE(260);
  return static_cast<int64_t>(0LL);
}

