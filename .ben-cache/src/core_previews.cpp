#include "ben_common.hpp"

ben::String core_previews__grove_preview_kind(const ben::String& path) {
  BEN_TRACE_FN("core_previews__grove_preview_kind", "src/core_previews.ben", 22);
  BEN_TRACE_LINE(23);
  if (core_fs__grove_is_dir(path)) {
    return ben::String("folder");
  }
  BEN_TRACE_LINE(25);
  auto ext = core_fs__grove_ext(core_fs__grove_basename(path));
  BEN_TRACE_LINE(26);
  if (((((((((ext == ben::String("png")) || (ext == ben::String("jpg"))) || (ext == ben::String("jpeg"))) || (ext == ben::String("webp"))) || (ext == ben::String("gif"))) || (ext == ben::String("bmp"))) || (ext == ben::String("svg"))) || (ext == ben::String("ppm")))) {
    return ben::String("image");
  }
  BEN_TRACE_LINE(28);
  if ((ext == ben::String("pdf"))) {
    return ben::String("pdf");
  }
  BEN_TRACE_LINE(30);
  if ((((((((((ext == ben::String("mp4")) || (ext == ben::String("mkv"))) || (ext == ben::String("webm"))) || (ext == ben::String("mov"))) || (ext == ben::String("avi"))) || (ext == ben::String("mp3"))) || (ext == ben::String("flac"))) || (ext == ben::String("ogg"))) || (ext == ben::String("wav")))) {
    return ben::String("av");
  }
  BEN_TRACE_LINE(32);
  if (((((((((ext == ben::String("zip")) || (ext == ben::String("tar"))) || (ext == ben::String("gz"))) || (ext == ben::String("xz"))) || (ext == ben::String("zst"))) || (ext == ben::String("7z"))) || (ext == ben::String("rar"))) || (ext == ben::String("iso")))) {
    return ben::String("archive");
  }
  BEN_TRACE_LINE(34);
  if ((ext == ben::String("md"))) {
    return ben::String("markdown");
  }
  BEN_TRACE_LINE(36);
  if ((((((((((((((((((((((ext == ben::String("ben")) || (ext == ben::String("rs"))) || (ext == ben::String("py"))) || (ext == ben::String("js"))) || (ext == ben::String("ts"))) || (ext == ben::String("c"))) || (ext == ben::String("cpp"))) || (ext == ben::String("h"))) || (ext == ben::String("qml"))) || (ext == ben::String("sh"))) || (ext == ben::String("json"))) || (ext == ben::String("toml"))) || (ext == ben::String("yaml"))) || (ext == ben::String("yml"))) || (ext == ben::String("txt"))) || (ext == ben::String("log"))) || (ext == ben::String("ini"))) || (ext == ben::String("conf"))) || (ext == ben::String("xml"))) || (ext == ben::String("html"))) || (ext == ben::String("css")))) {
    return ben::String("text");
  }
  BEN_TRACE_LINE(38);
  return ben::String("binary");
}

ben::String core_previews__grove_guess_lang(const ben::String& path) {
  BEN_TRACE_FN("core_previews__grove_guess_lang", "src/core_previews.ben", 40);
  BEN_TRACE_LINE(41);
  auto ext = core_fs__grove_ext(core_fs__grove_basename(path));
  BEN_TRACE_LINE(42);
  if ((ext == ben::String("ben"))) {
    return ben::String("BenLang");
  }
  BEN_TRACE_LINE(44);
  if ((ext == ben::String("rs"))) {
    return ben::String("Rust");
  }
  BEN_TRACE_LINE(46);
  if ((ext == ben::String("qml"))) {
    return ben::String("QML");
  }
  BEN_TRACE_LINE(48);
  if ((ext == ben::String("py"))) {
    return ben::String("Python");
  }
  BEN_TRACE_LINE(50);
  if ((ext == ben::String("js"))) {
    return ben::String("JavaScript");
  }
  BEN_TRACE_LINE(52);
  if ((ext == ben::String("ts"))) {
    return ben::String("TypeScript");
  }
  BEN_TRACE_LINE(54);
  if (((ext == ben::String("c")) || (ext == ben::String("h")))) {
    return ben::String("C");
  }
  BEN_TRACE_LINE(56);
  if (((ext == ben::String("cpp")) || (ext == ben::String("hpp")))) {
    return ben::String("C++");
  }
  BEN_TRACE_LINE(58);
  if ((ext == ben::String("sh"))) {
    return ben::String("Shell");
  }
  BEN_TRACE_LINE(60);
  if ((ext == ben::String("json"))) {
    return ben::String("JSON");
  }
  BEN_TRACE_LINE(62);
  if ((ext == ben::String("toml"))) {
    return ben::String("TOML");
  }
  BEN_TRACE_LINE(64);
  if ((ext == ben::String("md"))) {
    return ben::String("Markdown");
  }
  BEN_TRACE_LINE(66);
  return ben::String("Plain Text");
}

ben::Array<ben::String> core_previews__grove_read_text_lines(const ben::String& path, int64_t max_lines) {
  BEN_TRACE_FN("core_previews__grove_read_text_lines", "src/core_previews.ben", 68);
  BEN_TRACE_LINE(69);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(70);
  if (((!fs__path_exists(path)) || core_fs__grove_is_dir(path))) {
    return out;
  }
  BEN_TRACE_LINE(72);
  auto raw = ben::or_else(fs__read_text(path), ben::String(""));
  BEN_TRACE_LINE(73);
  if (raw.empty()) {
    return out;
  }
  BEN_TRACE_LINE(75);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& ln : __ben_iter) {
    out.push_back(ln);
    if ((__ben_field_or_len(out) >= max_lines)) {
      break;
    }
  } }
  BEN_TRACE_LINE(79);
  return out;
}

ben::String core_previews__grove_media_summary(const ben::String& path) {
  BEN_TRACE_FN("core_previews__grove_media_summary", "src/core_previews.ben", 81);
  BEN_TRACE_LINE(82);
  auto ffp = process__which(ben::String("ffprobe"));
  BEN_TRACE_LINE(83);
  if (ffp.empty()) {
    return (ben::String("Media file: ") + ben::to_str(core_fs__grove_basename(path)));
  }
  BEN_TRACE_LINE(85);
  auto r = process__run_cmd(ffp, ben::make_arr_or_tup(ben::String("-v"), ben::String("error"), ben::String("-show_entries"), ben::String("format=duration,bit_rate:stream=codec_name,width,height"), ben::String("-of"), ben::String("default=noprint_wrappers=1"), path));
  BEN_TRACE_LINE(86);
  auto txt = ben::or_else(r, ben::String("")).trim();
  BEN_TRACE_LINE(87);
  if (((!static_cast<bool>(r)) || txt.empty())) {
    return (ben::String("Media file: ") + ben::to_str(core_fs__grove_basename(path)));
  }
  BEN_TRACE_LINE(89);
  return txt;
}

FileInfoData core_previews__grove_inspect_file(const ben::String& path, bool with_hash) {
  BEN_TRACE_FN("core_previews__grove_inspect_file", "src/core_previews.ben", 91);
  BEN_TRACE_LINE(92);
  auto nm = core_fs__grove_basename(path);
  BEN_TRACE_LINE(93);
  auto is_d = core_fs__grove_is_dir(path);
  BEN_TRACE_LINE(94);
  int64_t sz = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(95);
  auto perms = ben::String("rwxr-xr-x");
  BEN_TRACE_LINE(96);
  auto owner = ben::String("ben");
  BEN_TRACE_LINE(97);
  auto mod = ben::String("");
  BEN_TRACE_LINE(98);
  if (fs__path_exists(path)) {
    auto r = process__run_cmd(ben::String("stat"), ben::make_arr_or_tup(ben::String("-c"), ben::String("%s\t%A\t%U\t%y"), path));
    if ((!(!static_cast<bool>(r)))) {
      auto cols = ben::str_split(ben::or_else(r, ben::String("")).trim(), ben::String("\t"));
      if ((__ben_field_or_len(cols) >= static_cast<int64_t>(4LL))) {
        sz = string__parse_i64(ben::get_idx<0>(cols), static_cast<int64_t>(0LL));
        perms = ben::get_idx<1>(cols);
        owner = ben::get_idx<2>(cols);
        mod = ben::get_idx<3>(cols);
        if ((__ben_field_or_len(mod) > static_cast<int64_t>(19LL))) {
          mod = ben::ben_slice(mod, static_cast<int64_t>(0LL), static_cast<int64_t>(19LL));
        }
      }
    }
  }
  BEN_TRACE_LINE(109);
  auto hash = ben::String("");
  BEN_TRACE_LINE(110);
  if (((with_hash && (!is_d)) && (sz < static_cast<int64_t>(50000000LL)))) {
    hash = core_ops__grove_checksum(path, ben::String("sha256"));
  }
  BEN_TRACE_LINE(112);
  auto pk = core_previews__grove_preview_kind(path);
  BEN_TRACE_LINE(113);
  int64_t lcnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(114);
  if (((pk == ben::String("text")) || (pk == ben::String("markdown")))) {
    lcnt = __ben_field_or_len(core_previews__grove_read_text_lines(path, static_cast<int64_t>(500LL)));
  }
  BEN_TRACE_LINE(116);
  return FileInfoData{nm, path, core_fs__grove_kind_label(nm, is_d), sz, core_fs__grove_format_size(sz), ben::move(perms), ben::move(owner), ben::move(mod), ben::move(hash), ben::move(pk), core_previews__grove_guess_lang(path), lcnt};
}

