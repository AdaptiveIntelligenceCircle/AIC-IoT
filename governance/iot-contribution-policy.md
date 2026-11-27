# AIC-IoT Contributor Guide (Governance Note)

**Status:** Experimental – November 2026  
**Applies to:** AdaptiveIntelligenceCircle/AIC-IoT

---

## 1. Purpose of this document

This document records the expectations for anyone who contributes to AIC-IoT.  
It is not a legal contract. It is a clear statement of the project’s posture so that contributors understand the boundaries before investing time.

AIC-IoT is part of the Adaptive Intelligence Circle ecosystem. It inherits the same core constraints:

- Ethical-from-kernel
- Fail-closed preference
- Under-claim
- Non-capture
- Human agency (NeedHuman where appropriate)
- Zero-donation / non-commercial spirit

---

## 2. What we welcome

We welcome careful contributions that:

- Improve clarity of ethical gating and fail-closed behavior
- Reduce the risk of over-claiming readiness or capabilities
- Strengthen auditability and inspectability
- Fix correctness or safety issues in experimental code
- Improve documentation of limitations and non-goals
- Add modest, well-scoped tests that demonstrate constraints

---

## 3. What we do not seek

We do not seek contributions that:

- Expand claims about production readiness, quantum-safety, or planetary scale
- Introduce monetization, token, or data-selling mechanisms
- Weaken ethical checks or make Allow the default in uncertain cases
- Bypass or hard-code around the Ethical Kernel interface
- Turn the project into a general-purpose IoT commercial platform
- Add heavy external dependencies that increase supply-chain or capture risk without strong justification

---

## 4. Contribution process (lightweight)

1. Open an issue first for any non-trivial change (design or architecture).
2. Keep pull requests focused and small.
3. Explicitly state how the change respects fail-closed and under-claim.
4. Do not introduce new public APIs that imply production guarantees.
5. All contributions are assumed to be offered under the same license as the repository (GPL-3.0).

---

## 5. Decision posture

- The project maintainers may decline contributions that increase claim surface or weaken ethical constraints, even if the code is technically correct.
- Silence does not mean consent to expand scope.
- In case of doubt, prefer the more restrictive (fail-closed, under-claim) interpretation.

---

## 6. Relationship to Human Meaning Network

AIC-IoT may eventually serve reflection or agency-supporting scenarios related to the Human Meaning Network.  
However, no contributor should assume that any particular feature is required for HMN, nor should HMN language be used to justify over-building.

---

## 7. Final note

Contributing to AIC-IoT means accepting that restraint is a feature.  
We value correct constraints more than feature velocity.

Thank you for reading before contributing.