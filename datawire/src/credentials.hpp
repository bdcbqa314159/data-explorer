#pragma once
#include <optional>
#include <string>

namespace datawire {

// The FRED API key, stored via the keyward credential SDK (OS keychain where
// available, encrypted/file fallback otherwise). The FRED_API_KEY env var still
// wins as the CI/scripting escape hatch.
std::optional<std::string> loadApiKey();
void saveApiKey(const std::string& key);

// Human-readable location of the underlying store (e.g. "macOS Keychain") for
// status output.
std::string storeLocation();

}  // namespace datawire
