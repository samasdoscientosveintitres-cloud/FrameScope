#pragma once
#include <optional>
#include <string>

// Contrato de honestidad: todo resultado declara su nivel de certeza.
enum class Certainty { Measured, Estimated, Unknown };

struct JumpRecord {
    int index;      // 1, 2, 3...
    int frame;      // contador de ticks del GJBaseGameLayer (SIN VERIFICAR, ver README)
    float x, y;     // posición del jugador al registrar el input
    bool isP1;
};

struct FrameWindowResult {
    Certainty certainty = Certainty::Unknown;
    std::optional<int> framesEarly; // solo con valor si Measured
    std::optional<int> framesLate;
    std::string note;
};

class IFrameWindowAnalyzer {
public:
    virtual ~IFrameWindowAnalyzer() = default;
    virtual FrameWindowResult analyze(JumpRecord const& jump) = 0;
};

// Implementación actual: NO calcula nada. Siempre "Unknown".
class NullFrameWindowAnalyzer final : public IFrameWindowAnalyzer {
public:
    FrameWindowResult analyze(JumpRecord const&) override {
        return { Certainty::Unknown, std::nullopt, std::nullopt,
                 "Frame Window no implementado" };
    }
};
