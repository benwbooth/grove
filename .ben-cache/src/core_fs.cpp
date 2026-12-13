#include "ben_common.hpp"

ben::String core_fs__grove_basename(const ben::String& p) {
  BEN_TRACE_FN("core_fs__grove_basename", "src/core_fs.ben", 40);
  BEN_TRACE_LINE(41);
  if ((p == ben::String("/"))) {
    return ben::String("/");
  }
  BEN_TRACE_LINE(43);
  if ((p == ben::String("recent:///"))) {
    return ben::String("Recents");
  }
  BEN_TRACE_LINE(45);
  if ((p == ben::String("trash:///"))) {
    return ben::String("Trash");
  }
  BEN_TRACE_LINE(47);
  if ((p == ben::String("computer:///"))) {
    return ben::String("Computer");
  }
  BEN_TRACE_LINE(49);
  if (ben::str_starts_with(p, ben::String("search:"))) {
    return ben::String("Search Results");
  }
  BEN_TRACE_LINE(51);
  if (ben::str_starts_with(p, ben::String("tag:"))) {
    return (ben::String("Tag: ") + ben::to_str(ben::ben_slice(p, static_cast<int64_t>(4LL), static_cast<int64_t>(p.size()))));
  }
  BEN_TRACE_LINE(53);
  auto parts = ben::str_split(p, ben::String("/"));
  BEN_TRACE_LINE(54);
  auto n = __ben_field_or_len(parts);
  BEN_TRACE_LINE(55);
  if ((n == static_cast<int64_t>(0LL))) {
    return p;
  }
  BEN_TRACE_LINE(57);
  auto last = parts[(n - static_cast<int64_t>(1LL))];
  BEN_TRACE_LINE(58);
  if ((last.empty() && (n >= static_cast<int64_t>(2LL)))) {
    return parts[(n - static_cast<int64_t>(2LL))];
  }
  BEN_TRACE_LINE(60);
  return last;
}

ben::String core_fs__grove_parent_dir(const ben::String& p) {
  BEN_TRACE_FN("core_fs__grove_parent_dir", "src/core_fs.ben", 62);
  BEN_TRACE_LINE(63);
  if (((((p.empty() || (p == ben::String("/"))) || ben::contains_any(p, ben::String(":///"))) || ben::str_starts_with(p, ben::String("search:"))) || ben::str_starts_with(p, ben::String("tag:")))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(65);
  auto trimmed = p;
  BEN_TRACE_LINE(66);
  while (((__ben_field_or_len(trimmed) > static_cast<int64_t>(1LL)) && ben::str_ends_with(trimmed, ben::String("/")))) {
    trimmed = ben::ben_slice(trimmed, static_cast<int64_t>(0LL), (__ben_field_or_len(trimmed) - static_cast<int64_t>(1LL)));
  }
  BEN_TRACE_LINE(68);
  auto parts = ben::str_split(trimmed, ben::String("/"));
  BEN_TRACE_LINE(69);
  if ((__ben_field_or_len(parts) <= static_cast<int64_t>(2LL))) {
    return ben::String("/");
  }
  BEN_TRACE_LINE(71);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(72);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(73);
  while ((i < (__ben_field_or_len(parts) - static_cast<int64_t>(1LL)))) {
    out.push_back(parts[i]);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(76);
  auto res = ben::str_join(out, ben::String("/"));
  BEN_TRACE_LINE(77);
  if (res.empty()) {
    return ben::String("/");
  }
  BEN_TRACE_LINE(79);
  return res;
}

ben::String core_fs__grove_path_from_uri(const ben::String& raw) {
  BEN_TRACE_FN("core_fs__grove_path_from_uri", "src/core_fs.ben", 81);
  BEN_TRACE_LINE(82);
  auto t = raw.trim();
  BEN_TRACE_LINE(83);
  if ((!ben::str_starts_with(t, ben::String("file://")))) {
    return t;
  }
  BEN_TRACE_LINE(85);
  auto p = ben::ben_slice(t, static_cast<int64_t>(7LL), static_cast<int64_t>(t.size()));
  BEN_TRACE_LINE(86);
  p = string__replace_all(p, ben::make_arr_or_tup(ben::String("%20"), ben::String(" "), ben::String("%25"), ben::String("%"), ben::String("%23"), ben::String("#"), ben::String("%3F"), ben::String("?"), ben::String("%26"), ben::String("&")));
  BEN_TRACE_LINE(87);
  if (p.empty()) {
    return ben::String("/");
  }
  BEN_TRACE_LINE(89);
  return p;
}

ben::String core_fs__grove_to_upper(const ben::String& s) {
  BEN_TRACE_FN("core_fs__grove_to_upper", "src/core_fs.ben", 91);
  BEN_TRACE_LINE(92);
  auto out = ben::String("");
  BEN_TRACE_LINE(93);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(94);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(95);
  while ((i < n)) {
    auto c = ben::ben_slice(s, i, (i + static_cast<int64_t>(1LL)));
    if ((c == ben::String("a"))) {
      out = (out + ben::String("A"));
    } else {
      if ((c == ben::String("b"))) {
        out = (out + ben::String("B"));
      } else {
        if ((c == ben::String("c"))) {
          out = (out + ben::String("C"));
        } else {
          if ((c == ben::String("d"))) {
            out = (out + ben::String("D"));
          } else {
            if ((c == ben::String("e"))) {
              out = (out + ben::String("E"));
            } else {
              if ((c == ben::String("f"))) {
                out = (out + ben::String("F"));
              } else {
                if ((c == ben::String("g"))) {
                  out = (out + ben::String("G"));
                } else {
                  if ((c == ben::String("h"))) {
                    out = (out + ben::String("H"));
                  } else {
                    if ((c == ben::String("i"))) {
                      out = (out + ben::String("I"));
                    } else {
                      if ((c == ben::String("j"))) {
                        out = (out + ben::String("J"));
                      } else {
                        if ((c == ben::String("k"))) {
                          out = (out + ben::String("K"));
                        } else {
                          if ((c == ben::String("l"))) {
                            out = (out + ben::String("L"));
                          } else {
                            if ((c == ben::String("m"))) {
                              out = (out + ben::String("M"));
                            } else {
                              if ((c == ben::String("n"))) {
                                out = (out + ben::String("N"));
                              } else {
                                if ((c == ben::String("o"))) {
                                  out = (out + ben::String("O"));
                                } else {
                                  if ((c == ben::String("p"))) {
                                    out = (out + ben::String("P"));
                                  } else {
                                    if ((c == ben::String("q"))) {
                                      out = (out + ben::String("Q"));
                                    } else {
                                      if ((c == ben::String("r"))) {
                                        out = (out + ben::String("R"));
                                      } else {
                                        if ((c == ben::String("s"))) {
                                          out = (out + ben::String("S"));
                                        } else {
                                          if ((c == ben::String("t"))) {
                                            out = (out + ben::String("T"));
                                          } else {
                                            if ((c == ben::String("u"))) {
                                              out = (out + ben::String("U"));
                                            } else {
                                              if ((c == ben::String("v"))) {
                                                out = (out + ben::String("V"));
                                              } else {
                                                if ((c == ben::String("w"))) {
                                                  out = (out + ben::String("W"));
                                                } else {
                                                  if ((c == ben::String("x"))) {
                                                    out = (out + ben::String("X"));
                                                  } else {
                                                    if ((c == ben::String("y"))) {
                                                      out = (out + ben::String("Y"));
                                                    } else {
                                                      if ((c == ben::String("z"))) {
                                                        out = (out + ben::String("Z"));
                                                      } else {
                                                        out = (out + c);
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
  BEN_TRACE_LINE(152);
  return out;
}

bool core_fs__grove_is_dir(const ben::String& p) {
  BEN_TRACE_FN("core_fs__grove_is_dir", "src/core_fs.ben", 154);
  BEN_TRACE_LINE(155);
  return fs_is_dir(p);
}

ben::String core_fs__grove_ext(const ben::String& name) {
  BEN_TRACE_FN("core_fs__grove_ext", "src/core_fs.ben", 157);
  BEN_TRACE_LINE(158);
  if ((!ben::contains_any(name, ben::String(".")))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(160);
  auto parts = ben::str_split(name, ben::String("."));
  BEN_TRACE_LINE(161);
  if ((__ben_field_or_len(parts) <= static_cast<int64_t>(1LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(163);
  auto last = parts[(__ben_field_or_len(parts) - static_cast<int64_t>(1LL))];
  BEN_TRACE_LINE(164);
  if (((__ben_field_or_len(last) == static_cast<int64_t>(0LL)) || (__ben_field_or_len(last) > static_cast<int64_t>(12LL)))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(166);
  return string__to_ascii_lower(last);
}

ben::String core_fs__grove_kind_label(const ben::String& name, bool is_dir) {
  BEN_TRACE_FN("core_fs__grove_kind_label", "src/core_fs.ben", 168);
  BEN_TRACE_LINE(169);
  if (is_dir) {
    return ben::String("Folder");
  }
  BEN_TRACE_LINE(171);
  auto ext = core_fs__grove_ext(name);
  BEN_TRACE_LINE(172);
  if (((((((((((ext == ben::String("png")) || (ext == ben::String("jpg"))) || (ext == ben::String("jpeg"))) || (ext == ben::String("webp"))) || (ext == ben::String("gif"))) || (ext == ben::String("svg"))) || (ext == ben::String("heic"))) || (ext == ben::String("avif"))) || (ext == ben::String("bmp"))) || (ext == ben::String("tiff")))) {
    return ben::String("Image");
  }
  BEN_TRACE_LINE(174);
  if (((((((ext == ben::String("mp4")) || (ext == ben::String("mkv"))) || (ext == ben::String("webm"))) || (ext == ben::String("mov"))) || (ext == ben::String("avi"))) || (ext == ben::String("m4v")))) {
    return ben::String("Video");
  }
  BEN_TRACE_LINE(176);
  if (((((((ext == ben::String("mp3")) || (ext == ben::String("flac"))) || (ext == ben::String("ogg"))) || (ext == ben::String("wav"))) || (ext == ben::String("m4a"))) || (ext == ben::String("opus")))) {
    return ben::String("Audio");
  }
  BEN_TRACE_LINE(178);
  if ((ext == ben::String("pdf"))) {
    return ben::String("PDF document");
  }
  BEN_TRACE_LINE(180);
  if (((((ext == ben::String("md")) || (ext == ben::String("txt"))) || (ext == ben::String("rst"))) || (ext == ben::String("org")))) {
    return ben::String("Plain text");
  }
  BEN_TRACE_LINE(182);
  if (((((((((((((((ext == ben::String("ben")) || (ext == ben::String("rs"))) || (ext == ben::String("py"))) || (ext == ben::String("js"))) || (ext == ben::String("ts"))) || (ext == ben::String("c"))) || (ext == ben::String("cpp"))) || (ext == ben::String("h"))) || (ext == ben::String("qml"))) || (ext == ben::String("sh"))) || (ext == ben::String("json"))) || (ext == ben::String("toml"))) || (ext == ben::String("yaml"))) || (ext == ben::String("yml")))) {
    return ben::String("Source code");
  }
  BEN_TRACE_LINE(184);
  if ((((((((((ext == ben::String("zip")) || (ext == ben::String("tar"))) || (ext == ben::String("gz"))) || (ext == ben::String("xz"))) || (ext == ben::String("zst"))) || (ext == ben::String("7z"))) || (ext == ben::String("rar"))) || (ext == ben::String("iso"))) || (ext == ben::String("bz2")))) {
    return ben::String("Archive");
  }
  BEN_TRACE_LINE(186);
  if ((((((((ext == ben::String("doc")) || (ext == ben::String("docx"))) || (ext == ben::String("odt"))) || (ext == ben::String("xlsx"))) || (ext == ben::String("ods"))) || (ext == ben::String("pptx"))) || (ext == ben::String("odp")))) {
    return ben::String("Office document");
  }
  BEN_TRACE_LINE(188);
  if (ext.empty()) {
    return ben::String("Document");
  }
  BEN_TRACE_LINE(190);
  return (ben::to_str(core_fs__grove_to_upper(ext)) + ben::String(" file"));
}

ben::String core_fs__grove_format_size(int64_t bytes) {
  BEN_TRACE_FN("core_fs__grove_format_size", "src/core_fs.ben", 192);
  BEN_TRACE_LINE(193);
  if ((bytes < static_cast<int64_t>(0LL))) {
    return ben::String("--");
  }
  BEN_TRACE_LINE(195);
  if ((bytes < static_cast<int64_t>(1000LL))) {
    return (ben::to_str(bytes) + ben::String(" B"));
  }
  BEN_TRACE_LINE(197);
  if ((bytes < static_cast<int64_t>(1000000LL))) {
    auto kb = (bytes / static_cast<int64_t>(1000LL));
    return (ben::to_str(kb) + ben::String(" KB"));
  }
  BEN_TRACE_LINE(200);
  if ((bytes < static_cast<int64_t>(1000000000LL))) {
    auto mb_t = ((bytes * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1000000LL));
    auto w = (mb_t / static_cast<int64_t>(10LL));
    auto f = (mb_t % static_cast<int64_t>(10LL));
    return (ben::to_str(w) + ben::String(".") + ben::to_str(f) + ben::String(" MB"));
  }
  BEN_TRACE_LINE(205);
  if ((bytes < static_cast<int64_t>(1000000000000LL))) {
    auto gb_t = ((bytes * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1000000000LL));
    auto w = (gb_t / static_cast<int64_t>(10LL));
    auto f = (gb_t % static_cast<int64_t>(10LL));
    return (ben::to_str(w) + ben::String(".") + ben::to_str(f) + ben::String(" GB"));
  }
  BEN_TRACE_LINE(210);
  auto tb_t = ((bytes * static_cast<int64_t>(10LL)) / static_cast<int64_t>(1000000000000LL));
  BEN_TRACE_LINE(211);
  auto w = (tb_t / static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(212);
  auto f = (tb_t % static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(213);
  return (ben::to_str(w) + ben::String(".") + ben::to_str(f) + ben::String(" TB"));
}

ben::Array<int64_t> core_fs__grove_free_space(const ben::String& path) {
  BEN_TRACE_FN("core_fs__grove_free_space", "src/core_fs.ben", 215);
  BEN_TRACE_LINE(216);
  if (((path.empty() || (!ben::str_starts_with(path, ben::String("/")))) || (!fs__path_exists(path)))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(218);
  auto r = process__run_cmd(ben::String("df"), ben::make_arr_or_tup(ben::String("-B1"), ben::String("-P"), path));
  BEN_TRACE_LINE(219);
  if ((!static_cast<bool>(r))) {
    return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(221);
  int64_t line_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(222);
  auto txt = ben::or_else(r, ben::String(""));
  BEN_TRACE_LINE(223);
  { auto __ben_iter = ben::RsValue::field_or_lines(txt);
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if (t.empty()) {
      continue;
    }
    if ((line_idx == static_cast<int64_t>(1LL))) {
      ben::Array<ben::String> cols;
      { auto __ben_iter = ben::str_split(t, ben::String(" "));
      for (const auto& tok : __ben_iter) {
        if ((!tok.empty())) {
          cols.push_back(tok);
        }
      } }
      if ((__ben_field_or_len(cols) >= static_cast<int64_t>(4LL))) {
        auto total_b = string__parse_i64(ben::get_idx<1>(cols), static_cast<int64_t>(0LL));
        auto avail_b = string__parse_i64(ben::get_idx<3>(cols), static_cast<int64_t>(0LL));
        return ben::make_arr_or_tup(avail_b, total_b);
      }
    }
    line_idx += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(237);
  return ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
}

int64_t core_fs___cmp_entries(const DirEntry& a, const DirEntry& b, const ben::String& sort_key, bool descending, bool folders_first) {
  BEN_TRACE_FN("core_fs___cmp_entries", "src/core_fs.ben", 239);
  BEN_TRACE_LINE(240);
  if ((folders_first && (a.is_dir != b.is_dir))) {
    if (a.is_dir) {
      return (-static_cast<int64_t>(1LL));
    }
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(244);
  int64_t cmp = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(245);
  if ((sort_key == ben::String("size"))) {
    if ((a.size < b.size)) {
      cmp = (-static_cast<int64_t>(1LL));
    } else {
      if ((a.size > b.size)) {
        cmp = static_cast<int64_t>(1LL);
      }
    }
  } else {
    if ((sort_key == ben::String("kind"))) {
      auto ka = string__to_ascii_lower(a.kind);
      auto kb = string__to_ascii_lower(b.kind);
      if ((ka < kb)) {
        cmp = (-static_cast<int64_t>(1LL));
      } else {
        if ((ka > kb)) {
          cmp = static_cast<int64_t>(1LL);
        }
      }
    } else {
      if ((sort_key == ben::String("modified"))) {
        if ((a.mtime < b.mtime)) {
          cmp = (-static_cast<int64_t>(1LL));
        } else {
          if ((a.mtime > b.mtime)) {
            cmp = static_cast<int64_t>(1LL);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(262);
  if ((cmp == static_cast<int64_t>(0LL))) {
    auto na = string__to_ascii_lower(a.name);
    auto nb = string__to_ascii_lower(b.name);
    if ((na < nb)) {
      cmp = (-static_cast<int64_t>(1LL));
    } else {
      if ((na > nb)) {
        cmp = static_cast<int64_t>(1LL);
      } else {
        if ((a.name < b.name)) {
          cmp = (-static_cast<int64_t>(1LL));
        } else {
          if ((a.name > b.name)) {
            cmp = static_cast<int64_t>(1LL);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(273);
  if (descending) {
    return (static_cast<int64_t>(0LL) - cmp);
  }
  BEN_TRACE_LINE(275);
  return cmp;
}

void core_fs___merge_sort_rec(ben::Array<DirEntry>& arr, ben::Array<DirEntry>& tmp, int64_t lo, int64_t hi, const ben::String& sort_key, bool descending, bool folders_first) {
  BEN_TRACE_FN("core_fs___merge_sort_rec", "src/core_fs.ben", 277);
  BEN_TRACE_LINE(278);
  if (((hi - lo) <= static_cast<int64_t>(16LL))) {
    auto i = (lo + static_cast<int64_t>(1LL));
    while ((i < hi)) {
      auto key_item = arr[i];
      auto j = (i - static_cast<int64_t>(1LL));
      while (((j >= lo) && (core_fs___cmp_entries(arr[j], key_item, sort_key, descending, folders_first) > static_cast<int64_t>(0LL)))) {
        arr.set((j + static_cast<int64_t>(1LL)), arr[j]);
        j -= static_cast<int64_t>(1LL);
      }
      arr.set((j + static_cast<int64_t>(1LL)), key_item);
      i += static_cast<int64_t>(1LL);
    }
    return;
  }
  BEN_TRACE_LINE(289);
  auto mid = (lo + ((hi - lo) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(290);
  core_fs___merge_sort_rec(arr, tmp, lo, mid, sort_key, descending, folders_first);
  BEN_TRACE_LINE(291);
  core_fs___merge_sort_rec(arr, tmp, mid, hi, sort_key, descending, folders_first);
  BEN_TRACE_LINE(292);
  auto li = lo;
  BEN_TRACE_LINE(293);
  auto ri = mid;
  BEN_TRACE_LINE(294);
  auto k = lo;
  BEN_TRACE_LINE(295);
  while (((li < mid) && (ri < hi))) {
    if ((core_fs___cmp_entries(arr[li], arr[ri], sort_key, descending, folders_first) <= static_cast<int64_t>(0LL))) {
      tmp.set(k, arr[li]);
      li += static_cast<int64_t>(1LL);
    } else {
      tmp.set(k, arr[ri]);
      ri += static_cast<int64_t>(1LL);
    }
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(303);
  while ((li < mid)) {
    tmp.set(k, arr[li]);
    li += static_cast<int64_t>(1LL);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(307);
  while ((ri < hi)) {
    tmp.set(k, arr[ri]);
    ri += static_cast<int64_t>(1LL);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(311);
  auto p = lo;
  BEN_TRACE_LINE(312);
  while ((p < hi)) {
    arr.set(p, tmp[p]);
    p += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(315);
  ben::Unit{};
}

ben::Array<DirEntry> core_fs__grove_sort_entries(const ben::Array<DirEntry>& entries, const ben::String& sort_key, bool descending, bool folders_first) {
  BEN_TRACE_FN("core_fs__grove_sort_entries", "src/core_fs.ben", 317);
  BEN_TRACE_LINE(318);
  ben::Array<DirEntry> out;
  BEN_TRACE_LINE(319);
  ben::Array<DirEntry> tmp;
  BEN_TRACE_LINE(320);
  { auto __ben_iter = entries;
  for (const auto& e : __ben_iter) {
    out.push_back(e);
    tmp.push_back(e);
  } }
  BEN_TRACE_LINE(323);
  if ((__ben_field_or_len(out) > static_cast<int64_t>(1LL))) {
    core_fs___merge_sort_rec(out, tmp, static_cast<int64_t>(0LL), __ben_field_or_len(out), sort_key, descending, folders_first);
  }
  BEN_TRACE_LINE(325);
  return out;
}

ben::Array<ben::String> core_fs___load_meta_map(const ben::String& dir) {
  BEN_TRACE_FN("core_fs___load_meta_map", "src/core_fs.ben", 327);
  BEN_TRACE_LINE(328);
  auto esc = string__replace_all(dir, ben::make_arr_or_tup(ben::String("'"), ben::String("'\\''")));
  BEN_TRACE_LINE(329);
  auto r = process__run_sh((ben::String("cd '") + ben::to_str(esc) + ben::String("' 2>/dev/null && stat -c '%n\t%s\t%Y' -- * 2>/dev/null || true")));
  BEN_TRACE_LINE(330);
  if ((!static_cast<bool>(r))) {
    return {};
  }
  BEN_TRACE_LINE(332);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(333);
  auto txt = ben::or_else(r, ben::String(""));
  BEN_TRACE_LINE(334);
  { auto __ben_iter = ben::RsValue::field_or_lines(txt);
  for (const auto& ln : __ben_iter) {
    if ((!ln.empty())) {
      out.push_back(ln);
    }
  } }
  BEN_TRACE_LINE(337);
  return out;
}

ben::String core_fs__grove_trash_dir() {
  BEN_TRACE_FN("core_fs__grove_trash_dir", "src/core_fs.ben", 339);
  BEN_TRACE_LINE(340);
  auto xdg = ben::or_else(env__get_env(ben::String("XDG_DATA_HOME")), ben::String(""));
  BEN_TRACE_LINE(341);
  if ((!xdg.empty())) {
    return (ben::to_str(xdg) + ben::String("/Trash"));
  }
  BEN_TRACE_LINE(343);
  auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(344);
  return (ben::to_str(home) + ben::String("/.local/share/Trash"));
}

int64_t core_fs__grove_trash_count() {
  BEN_TRACE_FN("core_fs__grove_trash_count", "src/core_fs.ben", 346);
  BEN_TRACE_LINE(347);
  auto files_dir = (ben::to_str(core_fs__grove_trash_dir()) + ben::String("/files"));
  BEN_TRACE_LINE(348);
  if ((!fs__path_exists(files_dir))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(350);
  int64_t cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(351);
  { auto __ben_iter = fs__list_dir(files_dir);
  for (const auto& nm : __ben_iter) {
    if ((((!nm.empty()) && (nm != ben::String("."))) && (nm != ben::String("..")))) {
      cnt += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(354);
  return cnt;
}

DirListing core_fs__grove_read_trash() {
  BEN_TRACE_FN("core_fs__grove_read_trash", "src/core_fs.ben", 356);
  BEN_TRACE_LINE(357);
  auto files_dir = (ben::to_str(core_fs__grove_trash_dir()) + ben::String("/files"));
  BEN_TRACE_LINE(358);
  ben::Array<DirEntry> entries;
  BEN_TRACE_LINE(359);
  int64_t dirs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(360);
  int64_t files = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(361);
  if (fs__path_exists(files_dir)) {
    { auto __ben_iter = fs__list_dir(files_dir);
    for (const auto& nm : __ben_iter) {
      if (((nm.empty() || (nm == ben::String("."))) || (nm == ben::String("..")))) {
        continue;
      }
      auto fp = (ben::to_str(files_dir) + ben::String("/") + ben::to_str(nm));
      auto is_d = fs_is_dir(fp);
      if (is_d) {
        dirs += static_cast<int64_t>(1LL);
      } else {
        files += static_cast<int64_t>(1LL);
      }
      entries.push_back(DirEntry{nm, fp, is_d, ben::str_starts_with(nm, ben::String(".")), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), core_fs__grove_kind_label(nm, is_d), core_fs__grove_ext(nm), ben::String(""), false, ben::String("")});
    } }
  }
  BEN_TRACE_LINE(384);
  auto sorted = core_fs__grove_sort_entries(entries, ben::String("name"), false, true);
  BEN_TRACE_LINE(385);
  return DirListing{ben::String("trash:///"), ben::String("Trash"), ben::move(sorted), dirs, files, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("")};
}

DirListing core_fs__grove_read_recents() {
  BEN_TRACE_FN("core_fs__grove_read_recents", "src/core_fs.ben", 396);
  BEN_TRACE_LINE(397);
  auto home = ben::or_else(env__get_env(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(398);
  auto xdg = ben::or_else(env__get_env(ben::String("XDG_DATA_HOME")), (ben::to_str(home) + ben::String("/.local/share")));
  BEN_TRACE_LINE(399);
  auto xbel = (ben::to_str(xdg) + ben::String("/recently-used.xbel"));
  BEN_TRACE_LINE(400);
  ben::Array<DirEntry> entries;
  BEN_TRACE_LINE(401);
  ben::Array<ben::String> seen;
  BEN_TRACE_LINE(402);
  if (fs__path_exists(xbel)) {
    auto raw = ben::or_else(fs__read_text(xbel), ben::String(""));
    { auto __ben_iter = ben::RsValue::field_or_lines(raw);
    for (const auto& ln : __ben_iter) {
      if (ben::contains_any(ln, ben::String("href=\"file://"))) {
        auto parts = ben::str_split(ln, ben::String("href=\"file://"));
        if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
          auto sub = ben::str_split(ben::get_idx<1>(parts), ben::String("\""));
          if ((__ben_field_or_len(sub) >= static_cast<int64_t>(1LL))) {
            auto fp = core_fs__grove_path_from_uri((ben::String("file://") + ben::get_idx<0>(sub)));
            if ((fs__path_exists(fp) && (!ben::contains_any(seen, fp)))) {
              seen.push_back(fp);
              auto nm = core_fs__grove_basename(fp);
              auto is_d = fs_is_dir(fp);
              entries.push_back(DirEntry{nm, fp, is_d, ben::str_starts_with(nm, ben::String(".")), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), core_fs__grove_kind_label(nm, is_d), core_fs__grove_ext(nm), ben::String(""), false, ben::String("")});
              if ((__ben_field_or_len(entries) >= static_cast<int64_t>(60LL))) {
                break;
              }
            }
          }
        }
      }
    } }
  }
  BEN_TRACE_LINE(430);
  if (entries.empty()) {
    { auto __ben_iter = fs__list_dir(home);
    for (const auto& nm : __ben_iter) {
      if ((nm.empty() || ben::str_starts_with(nm, ben::String(".")))) {
        continue;
      }
      auto fp = (ben::to_str(home) + ben::String("/") + ben::to_str(nm));
      auto is_d = fs_is_dir(fp);
      if ((!is_d)) {
        entries.push_back(DirEntry{nm, fp, false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), core_fs__grove_kind_label(nm, false), core_fs__grove_ext(nm), ben::String(""), false, ben::String("")});
      }
      if ((__ben_field_or_len(entries) >= static_cast<int64_t>(24LL))) {
        break;
      }
    } }
  }
  BEN_TRACE_LINE(453);
  int64_t dirs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(454);
  int64_t files = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(455);
  { auto __ben_iter = entries;
  for (const auto& e : __ben_iter) {
    if (e.is_dir) {
      dirs += static_cast<int64_t>(1LL);
    } else {
      files += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(460);
  return DirListing{ben::String("recent:///"), ben::String("Recents"), ben::move(entries), dirs, files, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String("")};
}

DirListing core_fs__grove_read_dir_opts(const ben::String& path, bool show_hidden, const ben::String& sort_key, bool descending, bool folders_first, bool with_stats) {
  BEN_TRACE_FN("core_fs__grove_read_dir_opts", "src/core_fs.ben", 471);
  BEN_TRACE_LINE(472);
  if ((path == ben::String("trash:///"))) {
    return core_fs__grove_read_trash();
  }
  BEN_TRACE_LINE(474);
  if ((path == ben::String("recent:///"))) {
    return core_fs__grove_read_recents();
  }
  BEN_TRACE_LINE(476);
  auto real_path = path;
  BEN_TRACE_LINE(477);
  if ((path == ben::String("computer:///"))) {
    real_path = ben::String("/");
  }
  BEN_TRACE_LINE(480);
  ben::Array<ben::String> raw_empty;
  BEN_TRACE_LINE(481);
  auto names = ben::or_else(fs_list_dir(real_path), raw_empty);
  BEN_TRACE_LINE(482);
  ben::Array<ben::String> meta_lines;
  BEN_TRACE_LINE(483);
  if (((with_stats || (sort_key == ben::String("size"))) || (sort_key == ben::String("modified")))) {
    meta_lines = core_fs___load_meta_map(real_path);
  }
  BEN_TRACE_LINE(486);
  ben::Array<DirEntry> entries;
  BEN_TRACE_LINE(487);
  int64_t dirs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(488);
  int64_t files = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(489);
  { auto __ben_iter = names;
  for (const auto& nm : __ben_iter) {
    if (((nm.empty() || (nm == ben::String("."))) || (nm == ben::String("..")))) {
      continue;
    }
    auto hid = ben::str_starts_with(nm, ben::String("."));
    if ((hid && (!show_hidden))) {
      continue;
    }
    auto fp = (ben::to_str(real_path) + ben::String("/") + ben::to_str(nm));
    if ((real_path == ben::String("/"))) {
      fp = (ben::String("/") + ben::to_str(nm));
    }
    auto is_d = fs_is_dir(fp);
    if (is_d) {
      dirs += static_cast<int64_t>(1LL);
    } else {
      files += static_cast<int64_t>(1LL);
    }
    int64_t fsz = static_cast<int64_t>(0LL);
    int64_t fmt = static_cast<int64_t>(0LL);
    if ((!meta_lines.empty())) {
      auto pfx = (ben::to_str(nm) + ben::String("\t"));
      { auto __ben_iter = meta_lines;
      for (const auto& ml : __ben_iter) {
        if (ben::str_starts_with(ml, pfx)) {
          auto cols = ben::str_split(ml, ben::String("\t"));
          if ((__ben_field_or_len(cols) >= static_cast<int64_t>(3LL))) {
            fsz = string__parse_i64(ben::get_idx<1>(cols), static_cast<int64_t>(0LL));
            fmt = string__parse_i64(ben::get_idx<2>(cols), static_cast<int64_t>(0LL));
          }
          break;
        }
      } }
    }
    entries.push_back(DirEntry{nm, fp, is_d, hid, fsz, fmt, core_fs__grove_kind_label(nm, is_d), core_fs__grove_ext(nm), ben::String(""), false, ben::String("")});
  } }
  BEN_TRACE_LINE(528);
  auto sorted = core_fs__grove_sort_entries(entries, sort_key, descending, folders_first);
  BEN_TRACE_LINE(529);
  auto sp = core_fs__grove_free_space(real_path);
  BEN_TRACE_LINE(530);
  auto avail_b = ben::get_idx<0>(sp);
  BEN_TRACE_LINE(531);
  auto tot_b = ben::get_idx<1>(sp);
  BEN_TRACE_LINE(532);
  auto ftxt = ben::String("");
  BEN_TRACE_LINE(533);
  if ((tot_b > static_cast<int64_t>(0LL))) {
    ftxt = (ben::to_str(core_fs__grove_format_size(avail_b)) + ben::String(" available"));
  }
  BEN_TRACE_LINE(535);
  return DirListing{real_path, core_fs__grove_basename(real_path), ben::move(sorted), dirs, files, ben::move(avail_b), ben::move(tot_b), ben::move(ftxt)};
}

DirListing core_fs__grove_read_dir(const ben::String& path) {
  BEN_TRACE_FN("core_fs__grove_read_dir", "src/core_fs.ben", 546);
  BEN_TRACE_LINE(547);
  return core_fs__grove_read_dir_opts(path, false, ben::String("name"), false, true, false);
}

ben::Array<ben::String> core_fs__grove_detect_mounts() {
  BEN_TRACE_FN("core_fs__grove_detect_mounts", "src/core_fs.ben", 549);
  BEN_TRACE_LINE(550);
  ben::Array<ben::String> empty;
  BEN_TRACE_LINE(551);
  auto raw = ben::or_else(fs_list_dir(ben::String("/mnt")), empty);
  BEN_TRACE_LINE(552);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(553);
  { auto __ben_iter = raw;
  for (const auto& m : __ben_iter) {
    if (((!m.empty()) && (!ben::str_starts_with(m, ben::String("."))))) {
      out.push_back(m);
    }
  } }
  BEN_TRACE_LINE(556);
  return out;
}

ben::Array<MountPlace> core_fs__grove_detect_mount_places() {
  BEN_TRACE_FN("core_fs__grove_detect_mount_places", "src/core_fs.ben", 558);
  BEN_TRACE_LINE(559);
  ben::Array<MountPlace> out;
  BEN_TRACE_LINE(560);
  ben::Array<ben::String> seen_paths;
  BEN_TRACE_LINE(561);
  auto mounts_raw = ben::or_else(fs__read_text(ben::String("/proc/mounts")), ben::String(""));
  BEN_TRACE_LINE(562);
  { auto __ben_iter = ben::RsValue::field_or_lines(mounts_raw);
  for (const auto& ln : __ben_iter) {
    auto cols = ben::str_split(ln, ben::String(" "));
    if ((__ben_field_or_len(cols) < static_cast<int64_t>(3LL))) {
      continue;
    }
    auto dev = ben::get_idx<0>(cols);
    auto mp = string__replace(ben::get_idx<1>(cols), ben::make_arr_or_tup(ben::String("\\040"), ben::String(" ")));
    auto fstype = ben::get_idx<2>(cols);
    if ((((!ben::str_starts_with(mp, ben::String("/mnt/"))) && (!ben::str_starts_with(mp, ben::String("/media/")))) && (!ben::str_starts_with(mp, ben::String("/run/media/"))))) {
      continue;
    }
    if (ben::contains_any(seen_paths, mp)) {
      continue;
    }
    seen_paths.push_back(mp);
    auto sp = core_fs__grove_free_space(mp);
    auto nm = core_fs__grove_basename(mp);
    auto is_ej = (((ben::str_starts_with(dev, ben::String("/dev/")) || ben::str_starts_with(mp, ben::String("/media/"))) || ben::str_starts_with(mp, ben::String("/run/media/"))) || ben::str_starts_with(mp, ben::String("/mnt/")));
    out.push_back(MountPlace{nm, mp, dev, fstype, ben::get_idx<1>(sp), ben::get_idx<0>(sp), is_ej, true});
  } }
  BEN_TRACE_LINE(588);
  { auto __ben_iter = core_fs__grove_detect_mounts();
  for (const auto& m : __ben_iter) {
    auto mp = (ben::String("/mnt/") + ben::to_str(m));
    if ((!ben::contains_any(seen_paths, mp))) {
      seen_paths.push_back(mp);
      auto sp = core_fs__grove_free_space(mp);
      out.push_back(MountPlace{m, mp, ben::String(""), ben::String(""), ben::get_idx<1>(sp), ben::get_idx<0>(sp), true, true});
    }
  } }
  BEN_TRACE_LINE(603);
  return out;
}

