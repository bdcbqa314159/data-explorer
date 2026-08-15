#include "credentials.hpp"

#include <keyward/default_store.hpp>
#include <keyward/schema.hpp>
#include <keyward/vault.hpp>

#include <cstdlib>

namespace datawire {

namespace {

constexpr const char* kApiKeyEnv = "FRED_API_KEY";  // CI/scripting escape hatch
constexpr const char* kApp = "datawire";            // keyward namespace
constexpr const char* kService = "fred";            // record name within the vault

// The FRED credential is a single field. keyward's schema drives storage,
// masking, and typed access from this one declaration.
struct FredCredential {
  std::string api_key;
  static keyward::Schema<FredCredential> schema() {
    return {{"api_key", &FredCredential::api_key, keyward::Sensitive}};
  }
};

}  // namespace

std::optional<std::string> loadApiKey() {
  if (const char* env = std::getenv(kApiKeyEnv); env && *env) return std::string(env);
  keyward::Vault vault{kApp};
  if (auto cred = vault.load<FredCredential>(kService)) return cred->api_key;
  return std::nullopt;
}

void saveApiKey(const std::string& key) {
  keyward::Vault vault{kApp};
  vault.save(kService, FredCredential{key});
}

std::string storeLocation() { return keyward::defaultSecretStore(kApp)->location(); }

}  // namespace datawire
