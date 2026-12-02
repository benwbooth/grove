{
  description = "grove: a Finder-style file manager with Dolphin's power (Rust + Qt Quick)";

  # The same nixpkgs revision as /etc/nixos, so grove uses the Qt build the
  # desktop's style and platform plugins were made for.
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/ab5c18fdedfc8f9bbc9d773f10a540790e2787a7";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAll = f: nixpkgs.lib.genAttrs systems (system: f nixpkgs.legacyPackages.${system});
      # (qtwebengine: it carries QtPdf, for PDF previews.)
      qtFor = pkgs: with pkgs.qt6; [ qtbase qtdeclarative qtsvg qtwayland qtmultimedia qtimageformats qtwebengine ];
      qtEnvFor = pkgs: pkgs.qt6.env "qt-grove-${pkgs.qt6.qtbase.version}" ((builtins.tail (qtFor pkgs)) ++ [ pkgs.libGL ]);
      # Small standard tools grove runs (thumbnails, archives, remote
      # places, devices, git status). All optional at run time.
      # Libraries grove links instead of running their command-line tools
      # (docs/NO_EXTERNAL_TOOLS.md).
      linkedFor = pkgs: with pkgs; [ libarchive libgit2 libssh2 openssl zlib ffmpeg-headless vips glib mupdf djvulibre libisofs libburn cups mpv-unwrapped parted ];
      # Programs grove still runs (docs/NO_EXTERNAL_TOOLS.md): drives are
      # separate services (FUSE mounts, rclone), not libraries.
      # Only the ones this nixpkgs still has: NixOS 26.11 removed simple-mtpfs,
      # jmtpfs and smbnetfs (unmaintained); phones then use aft-mtp-mount
      # (android-file-transfer). iPhones: ifuse.
      runtimeFor = pkgs: with pkgs; builtins.filter (p: (builtins.tryEval p).success)
        [ yt-dlp sshfs rclone simple-mtpfs android-file-transfer ifuse fuse3 cifs-utils smbnetfs ];
    in
    {
      packages = forAll (pkgs:
        let
          qtEnv = qtEnvFor pkgs;
          # (allowBuiltinFetchGit: tree-sitter-tessh, from Tessera's repository.)
          cargoDeps = pkgs.rustPlatform.importCargoLock { lockFile = ./Cargo.lock; allowBuiltinFetchGit = true; };
          src = pkgs.lib.cleanSourceWith {
            src = ./.;
            filter = path: type: !(type == "directory" && baseNameOf path == "target") && baseNameOf path != ".qt-env" && baseNameOf path != "result";
          };
          # Build in a persistent target directory (/var/tmp/cargo-nix, exposed
          # to the sandbox by the system flake) so rebuilds only recompile what
          # changed. Falls back to a throwaway directory when it isn't there.
          # kache stays out of these builds: CARGO_HOME is the build's own.
          persistentCargo = name: cargoArgs: ''
            runHook preBuild
            workDir=$TMPDIR/cargo-nix
            if [ -w /var/tmp/cargo-nix ]; then
              workDir=/var/tmp/cargo-nix/${name}
            fi
            # The store vendor copy only changes with Cargo.lock; the per-build
            # copy gets new mtimes, which would rebuild every dependency.
            # A fixed path for the vendored crates (a symlink, set under the lock
            # below): cargo fingerprints each dependency by its path, so a new
            # vendor folder in the store (any Cargo.lock change) rebuilt them all.
            sed -i "s|^directory = .*|directory = \"$workDir/vendor\"|" "$NIX_BUILD_TOP/.cargo/config.toml"
            (
              # Writable by everyone: each build may run as a different nixbld
              # user. Kept to this subshell so the outputs get normal modes.
              umask 000
              mkdir -p "$workDir/src" "$workDir/target"
              touch "$workDir"
              # One build at a time in this directory: devloop's builds of the
              # working tree (home-services devloop/nix-dev-build) run these
              # same steps, and two syncs into src/ would mix their files.
              exec {lock}>>"$workDir/.lock"
              flock "$lock"
              ln -sfn ${cargoDeps} "$workDir/vendor.new" && mv -fT "$workDir/vendor.new" "$workDir/vendor"
              # Nix seeds GCC with the output's hash (-frandom-seed), which
              # differs per commit and in devloop's builds; bindgen reruns on
              # any change to its clang flags, and everything above it with
              # it. A fixed seed keeps builds deterministic and reusable.
              for v in $(env | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*-frandom-seed=.*/\1/p'); do
                case ''${!v} in *-frandom-seed=*)
                  export "$v=$(sed 's/-frandom-seed=[^ ]*/-frandom-seed=${name}/g' <<<"''${!v}")" ;;
                esac
              done
              # Only rewrite files whose content changed (cargo checks mtimes).
              rsync -rc --no-times --no-perms --chmod=a+rwX --delete ./ "$workDir/src/"
              # mold links several times faster than the default linker.
              export RUSTFLAGS="''${RUSTFLAGS:-} -C link-arg=-fuse-ld=mold"
              # The linker wrapper rejects output paths outside the build dir.
              export NIX_ENFORCE_PURITY=0
              cd "$workDir/src"
              # cxx-qt copies its QML exports with fs::copy, which also
              # chmods the destination: that fails on a file left by another
              # nixbld user. The exports are regenerated every build anyway.
              rm -rf "$workDir/target/cxxqt"
              # Build scripts that copy files out of the read-only store
              # (fs::copy keeps the mode): libsqlite3-sys its bindings,
              # libssh2-sys and lzfse-sys their headers. A copy left by
              # another nixbld user is read-only to this one and the script
              # panics (lzfse.h, 2026-11-25). Any build-script run whose out/
              # holds a file this user can't write goes, fingerprint
              # included: with only out/ removed cargo still thinks the
              # script ran and the crate then fails to find its outputs.
              for d in "$workDir"/target/*/build/*; do
                [ -d "$d/out" ] || continue
                if [ -n "$(find "$d/out" -type f ! -writable -print -quit 2>/dev/null)" ]; then
                  rm -rf "$d" "$(dirname "$(dirname "$d")")/.fingerprint/$(basename "$d")"
                  continue
                fi
              done
              # fs::copy also chmods its destination, which only the owner
              # may: a writable file another nixbld user left in a build
              # script's out/ still fails (tree-sitter's stdlib-symbols.txt,
              # 2026-11-30). Copy such files over themselves (mode and times
              # kept) so this user owns them; cheaper than rerunning scripts.
              find "$workDir"/target -path '*/build/*/out/*' -type f ! -user "$(id -u)" -print0 2>/dev/null |
                while IFS= read -r -d "" f; do
                  cp -p "$f" "$f.own" 2>/dev/null && mv -f "$f.own" "$f" || rm -f "$f.own"
                done
              # A build script that copies a read-only file out of the store
              # (libsqlite3-sys's bindgen.rs) leaves a read-only copy, and its next
              # run can't copy over it: make such files writable first.
              find "$workDir"/target -path '*/build/*/out/*' -type f -user "$(id -u)" ! -perm -u+w \
                -exec chmod a+rwX {} + 2>/dev/null || true
              # The dev profile for incremental builds, but optimized as for
              # everyday use (it's the installed app): -O3, no debug info, no
              # debug assertions or overflow checks, whatever Cargo.toml's
              # dev profile says (it's for quick test builds).
              CARGO_PROFILE_DEV_OPT_LEVEL=3 CARGO_PROFILE_DEV_DEBUG=false \
              CARGO_PROFILE_DEV_DEBUG_ASSERTIONS=false CARGO_PROFILE_DEV_OVERFLOW_CHECKS=false \
              CARGO_HOME="$NIX_BUILD_TOP/.cargo" CARGO_TARGET_DIR="$workDir/target" \
                cargo build ${cargoArgs} --offline --locked -j "$NIX_BUILD_CORES"
              find "$workDir/target" -mindepth 1 -user "$(id -u)" ! -perm -o+w -exec chmod a+rwX {} + 2>/dev/null || true
            )
            ln -sfn "$workDir/target" target
            runHook postBuild
          '';
          grove = pkgs.rustPlatform.buildRustPackage {
            pname = "grove";
            version = (pkgs.lib.importTOML ./Cargo.toml).package.version;
            inherit src cargoDeps;
            # bindgenHook: libclang for ffmpeg-sys-next's bindings.
            nativeBuildInputs = [ pkgs.pkg-config pkgs.qt6.wrapQtAppsHook pkgs.qt6.qtbase pkgs.rsync pkgs.makeWrapper pkgs.rustPlatform.bindgenHook pkgs.mold pkgs.flock ];
            # Linked libraries (grove runs no external tools for these).
            buildInputs = qtFor pkgs ++ [ qtEnv pkgs.libGL ] ++ linkedFor pkgs;
            # cxx-qt wants every Qt module under one prefix.
            env.QMAKE = "${qtEnv}/bin/qmake";
            # Ghostscript, loaded privately by core/csrc/docs.c.
            env.GROVE_LIBGS = "${pkgs.ghostscript_headless}/lib/libgs.so";
            # dmgwiz turns on openssl's "vendored" feature (OpenSSL built from
            # source, which needs perl): link the system openssl instead.
            env.OPENSSL_NO_VENDOR = "1";
            preBuild = ''
              # (Qt's setup hook sets QMAKE to qtbase's alone.)
              export QMAKE=${qtEnv}/bin/qmake
            '';
            # The dev profile (optimized, incremental). devloop runs these
            # same steps on the working tree at every save, in the same
            # directory, so the system's build of a commit compiles nothing.
            buildPhase =
            persistentCargo "grove" "--profile dev -p grove -p grove-torrent";
            installPhase = ''
              runHook preInstall
              install -Dm755 target/debug/grove $out/bin/grove
              install -Dm755 target/debug/grove-torrent $out/bin/grove-torrent
              install -Dm644 data/grove-torrent.desktop $out/share/applications/grove-torrent.desktop
              # grove, grove-player, grove-preview, grove-archiver (scripts/gen-icons.py).
              for f in icons/*.svg; do
                install -Dm644 "$f" $out/share/icons/hicolor/scalable/apps/$(basename "$f")
              done
              install -Dm644 data/grove.desktop $out/share/applications/grove.desktop
              install -Dm644 data/grove-portal.desktop $out/share/applications/grove-portal.desktop
              install -Dm644 data/grove-player.desktop $out/share/applications/grove-player.desktop
              install -Dm644 data/grove-preview.desktop $out/share/applications/grove-preview.desktop
              install -Dm644 data/grove-archiver.desktop $out/share/applications/grove-archiver.desktop
              install -Dm644 data/grove-disk-utility.desktop $out/share/applications/grove-disk-utility.desktop
              install -Dm644 data/grove-disk-usage.desktop $out/share/applications/grove-disk-usage.desktop
              install -Dm644 data/grove-git.desktop $out/share/applications/grove-git.desktop
              install -Dm644 data/grove-chooser.desktop $out/share/applications/grove-chooser.desktop
              install -Dm644 data/grove.portal $out/share/xdg-desktop-portal/portals/grove.portal
              install -Dm644 data/mime/grove-tessh.xml $out/share/mime/packages/grove-tessh.xml
              mkdir -p $out/share/dbus-1/services
              for f in data/dbus/*.service; do
                sed "s|@bin@|$out/bin/grove|" "$f" > $out/share/dbus-1/services/$(basename "$f")
              done
              runHook postInstall
            '';
            doCheck = false;
            dontWrapQtApps = true;
            postFixup = ''
              wrapQtApp $out/bin/grove-torrent
              wrapQtApp $out/bin/grove \
                --suffix PATH : ${pkgs.lib.makeBinPath (runtimeFor pkgs)} \
                --set-default GROVE_FONT_DIR ${pkgs.inter}/share/fonts/truetype \
                --suffix XDG_DATA_DIRS : ${pkgs.lib.concatMapStringsSep ":" (p: "${p}/share") [ pkgs.whitesur-icon-theme ]}
            '';
            meta = {
              description = "A Finder-style file manager with Dolphin's power";
              homepage = "https://github.com/benwbooth/grove";
              license = pkgs.lib.licenses.mit;
              mainProgram = "grove";
              platforms = pkgs.lib.platforms.linux;
            };
          };
        in
        { default = grove; inherit grove; });

      apps = forAll (pkgs: {
        default = { type = "app"; program = "${self.packages.${pkgs.system}.default}/bin/grove"; };
      });

      # `nix develop`: Rust and the same Qt; plain `cargo` then uses the
      # host's kache setup (~/.cargo/config.toml).
      devShells = forAll (pkgs:
        let qtEnv = qtEnvFor pkgs; in
        {
          default = pkgs.mkShell {
            packages = [ pkgs.cargo pkgs.rustc pkgs.clippy pkgs.rustfmt pkgs.pkg-config qtEnv pkgs.libGL pkgs.git pkgs.imagemagick pkgs.xvfb-run pkgs.rustPlatform.bindgenHook ] ++ runtimeFor pkgs;
            buildInputs = linkedFor pkgs;
            QMAKE = "${qtEnv}/bin/qmake";
            GROVE_LIBGS = "${pkgs.ghostscript_headless}/lib/libgs.so";
            # Link with this shell's compiler (a system clang links against the
            # system glibc and the binary can't load this nixpkgs' Qt).
            "CARGO_TARGET_${pkgs.stdenv.hostPlatform.rust.cargoEnvVarTarget}_LINKER" = "cc";
            shellHook = ''
              ln -sfn ${qtEnv} .qt-env
              export NIX_LDFLAGS="''${NIX_LDFLAGS//"-rpath $out/lib"/}"
              export GROVE_FONT_DIR=''${GROVE_FONT_DIR:-${pkgs.inter}/share/fonts/truetype}
              export XDG_DATA_DIRS="${pkgs.whitesur-icon-theme}/share:''${XDG_DATA_DIRS:-}"
            '';
          };
        });
    };
}
