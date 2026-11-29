//! Shared filename matching for choosers, folder filters, archives and search.

/// A case-insensitive, whole-name shell pattern. Compile once per filter.
#[derive(Clone, Debug)]
pub struct GlobPattern(glob::Pattern);
impl GlobPattern {
    pub fn new(pattern: &str) -> Self {
        let lower = pattern.to_lowercase();
        // These are name/MIME filters, not recursive filesystem globs. Repeated
        // stars mean the same thing as one star (including inside a class).
        let mut normalized = String::new();
        for c in lower.chars() {
            if c != '*' || !normalized.ends_with('*') {
                normalized.push(c);
            }
        }
        Self(glob::Pattern::new(&normalized).unwrap_or_else(|_| {
            // A half-typed or malformed class is literal, never match-all.
            glob::Pattern::new(&glob::Pattern::escape(&lower)).unwrap()
        }))
    }
    pub fn matches(&self, name: &str) -> bool {
        self.0.matches(&name.to_lowercase())
    }
}

pub fn has_glob(query: &str) -> bool {
    query.contains(['*', '?', '['])
}

/// Plain text keeps the existing all-words substring search; wildcard input
/// matches the whole name. Also used for saved searches and archive filters.
#[derive(Default)]
pub struct NameMatcher {
    words: Vec<String>,
    glob: Option<GlobPattern>,
}
impl NameMatcher {
    pub fn new(query: &str) -> Self {
        let query = query.trim();
        if has_glob(query) {
            Self {
                words: vec![],
                glob: Some(GlobPattern::new(query)),
            }
        } else {
            Self {
                words: query
                    .to_lowercase()
                    .split_whitespace()
                    .map(str::to_owned)
                    .collect(),
                glob: None,
            }
        }
    }
    /// Archive filtering keeps a plain phrase together, while sharing glob
    /// syntax with the folder filter bar and search.
    pub fn substring(query: &str) -> Self {
        if has_glob(query) {
            Self::new(query)
        } else {
            Self {
                words: vec![query.to_lowercase()],
                glob: None,
            }
        }
    }
    pub fn matches(&self, name: &str) -> bool {
        if let Some(glob) = &self.glob {
            return glob.matches(name);
        }
        let lower = name.to_lowercase();
        self.words.iter().all(|w| lower.contains(w))
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    #[test]
    fn brackets_apply_to_every_file_type() {
        for (pattern, yes, no) in [
            (
                "*.[tT][oO][rR][rR][eE][nN][tT]",
                "日本語.TORRENT",
                "x.torrent.zip",
            ),
            ("*.[pP][nN][gG]", "photo.PNG", "photo.jpg"),
            ("report[0-9].pdf", "Report3.PDF", "reportx.pdf"),
            ("[abc]", "B", "d"),
            ("[!abc]*.txt", "draft.txt", "apple.txt"),
            ("[[]notes[]].md", "[notes].md", "notes.md"),
            ("?.txt", "猫.txt", "猫犬.txt"),
            (
                "application/[!x]*",
                "application/pdf",
                "application/x-bittorrent",
            ),
            ("**.[tT][xX][tT]", "notes.txt", "notes.md"),
        ] {
            assert!(GlobPattern::new(pattern).matches(yes), "{pattern} -> {yes}");
            assert!(!GlobPattern::new(pattern).matches(no), "{pattern} -> {no}");
            assert!(NameMatcher::substring(pattern).matches(yes));
            assert!(!NameMatcher::substring(pattern).matches(no));
            assert!(
                NameMatcher::new(pattern).matches(yes),
                "name filter {pattern} -> {yes}"
            );
            assert!(
                !NameMatcher::new(pattern).matches(no),
                "name filter {pattern} -> {no}"
            );
        }
    }
    #[test]
    fn plain_text_and_incomplete_brackets() {
        assert!(NameMatcher::new("report annual").matches("Annual REPORT 2026.pdf"));
        assert!(!NameMatcher::new("report annual").matches("Report 2026.pdf"));
        assert!(NameMatcher::new("").matches("anything"));
        assert!(NameMatcher::substring("annual report").matches("Annual REPORT 2026.pdf"));
        assert!(!NameMatcher::substring("annual report").matches("Report annual.pdf"));
        assert!(NameMatcher::new("notes[").matches("notes["));
        assert!(!NameMatcher::new("notes[").matches("anything"));
    }
}
