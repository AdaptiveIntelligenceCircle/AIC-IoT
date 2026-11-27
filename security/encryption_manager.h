// encryption_manager.h
// Placeholder interface for encryption concerns in AIC-IoT.
// Experimental – November 2026
//
// This header intentionally does not implement real cryptography.
// It only defines the shape of an encryption service so that
// higher layers can depend on an abstract boundary.
// Concrete implementations must be reviewed carefully and
// should not be claimed as quantum-safe unless independently verified.

#ifndef AIC_IOT_ENCRYPTION_MANAGER_H
#define AIC_IOT_ENCRYPTION_MANAGER_H

#include <string>
#include <vector>
#include <cstdint>
#include <optional>

namespace aic {
namespace iot {
namespace security {

struct EncryptResult {
    bool success = false;
    std::vector<uint8_t> ciphertext;
    std::string error;
};

struct DecryptResult {
    bool success = false;
    std::vector<uint8_t> plaintext;
    std::string error;
};

// Abstract encryption service.
// Implementations are responsible for key management and algorithm choice.
// Callers must treat all cryptographic claims with caution.
class IEncryptionManager {
public:
    virtual ~IEncryptionManager() = default;

    virtual EncryptResult encrypt(const std::vector<uint8_t>& plaintext,
                                  const std::string& key_id) = 0;

    virtual DecryptResult decrypt(const std::vector<uint8_t>& ciphertext,
                                  const std::string& key_id) = 0;

    // Optional: report the algorithm currently associated with a key.
    virtual std::optional<std::string> algorithm_name(const std::string& key_id) const {
        (void)key_id;
        return std::nullopt;
    }
};

// Null implementation that always fails.
// Useful as a safe default when no real crypto backend is configured.
class NullEncryptionManager : public IEncryptionManager {
public:
    EncryptResult encrypt(const std::vector<uint8_t>&,
                          const std::string&) override {
        EncryptResult r;
        r.success = false;
        r.error = "NullEncryptionManager: no crypto backend configured.";
        return r;
    }

    DecryptResult decrypt(const std::vector<uint8_t>&,
                          const std::string&) override {
        DecryptResult r;
        r.success = false;
        r.error = "NullEncryptionManager: no crypto backend configured.";
        return r;
    }
};

}  // namespace security
}  // namespace iot
}  // namespace aic

#endif  // AIC_IOT_ENCRYPTION_MANAGER_H