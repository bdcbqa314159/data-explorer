#pragma once

namespace datawire {

// Interactive FRED API-key setup: a small TUI with a masked input that validates
// the key against FRED (live request) and only stores it (via keyward, through
// saveApiKey) on success. Returns 0 if a key was validated and saved, 1 if
// cancelled/failed.
int runKeySetup();

}  // namespace datawire
