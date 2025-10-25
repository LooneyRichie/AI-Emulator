#pragma once

#include <memory>
#include <vector>
#include <unordered_map>
#include <string>
#include <functional>
#include <chrono>

namespace SymbolicAI {

// Forward declarations
class NeuralCPU;
class MemoryManager;
class ModelCore;
class VisualizationEngine;

/**
 * Neural Instruction Set Architecture (NISA)
 * The fundamental instruction set for neural computation emulation
 */
enum class NISAOpcode : uint32_t {
    // Memory Operations
    LOAD_TENSOR = 0x1000,
    STORE_TENSOR = 0x1001,
    ALLOC_MEMORY = 0x1002,
    FREE_MEMORY = 0x1003,
    
    // Neural Operations
    EMBED_TOKEN = 0x2000,
    ATTENTION = 0x2001,
    FEEDFORWARD = 0x2002,
    LAYER_NORM = 0x2003,
    ACTIVATION = 0x2004,
    
    // Flow Control
    JUMP = 0x3000,
    CONDITIONAL = 0x3001,
    LOOP = 0x3002,
    RETURN = 0x3003,
    
    // Symbolic Operations
    LOAD_SIGIL = 0x4000,
    QUANTUM_KEY = 0x4001,
    RITUAL_INVOKE = 0x4002,
    GLYPH_DECODE = 0x4003,
    
    // Visualization
    VIZ_TOKEN_FLOW = 0x5000,
    VIZ_ATTENTION = 0x5001,
    VIZ_ACTIVATION = 0x5002,
    
    // System
    HALT = 0xFFFF
};

/**
 * Neural Instruction Structure
 */
struct NeuralInstruction {
    NISAOpcode opcode;
    uint32_t dest_reg;
    uint32_t src1_reg;
    uint32_t src2_reg;
    float immediate;
    std::string symbol_ref;  // For symbolic operations
    
    NeuralInstruction(NISAOpcode op = NISAOpcode::HALT,
                     uint32_t dest = 0,
                     uint32_t src1 = 0,
                     uint32_t src2 = 0,
                     float imm = 0.0f,
                     const std::string& symbol = "")
        : opcode(op), dest_reg(dest), src1_reg(src1), 
          src2_reg(src2), immediate(imm), symbol_ref(symbol) {}
};

/**
 * Emulation State
 */
enum class EmulationState {
    UNINITIALIZED,
    LOADING_MODEL,
    BOOT_RITUAL,
    READY,
    EXECUTING,
    PAUSED,
    VISUALIZING,
    ERROR,
    HALTED
};

/**
 * Emulation Mode
 */
enum class EmulationMode {
    REALTIME,
    STEP_BY_STEP,
    BATCH_PROCESS,
    SYMBOLIC_TRACE
};

/**
 * Main Emulator Engine
 * Orchestrates the entire AI emulation process
 */
class EmulatorEngine {
public:
    EmulatorEngine();
    ~EmulatorEngine();
    
    // Core lifecycle
    bool initialize();
    void shutdown();
    
    // Model management
    bool loadModel(const std::string& model_path);
    bool compileModelToNISA(std::shared_ptr<ModelCore> model);
    void unloadModel();
    
    // Execution control
    void setEmulationMode(EmulationMode mode);
    EmulationMode getEmulationMode() const { return emulation_mode_; }
    
    void executeProgram();
    void step();
    void pause();
    void resume();
    void reset();
    
    // Input/Output
    void feedInput(const std::string& input);
    std::string getOutput();
    
    // State inspection
    EmulationState getState() const { return state_; }
    size_t getCurrentInstruction() const { return pc_; }
    size_t getTotalInstructions() const { return program_.size(); }
    
    // Visualization control
    void enableVisualization(bool enable = true);
    bool isVisualizationEnabled() const { return visualization_enabled_; }
    
    // Boot ritual system
    void setBootRitual(const std::string& ritual_name);
    void executeBootRitual();
    
    // Performance metrics
    struct Metrics {
        std::chrono::microseconds execution_time{0};
        uint64_t instructions_executed{0};
        uint64_t tokens_processed{0};
        float tokens_per_second{0.0f};
        size_t memory_usage_bytes{0};
    };
    
    const Metrics& getMetrics() const { return metrics_; }
    
    // Error handling
    std::string getLastError() const { return last_error_; }
    
    // Event callbacks
    using StateChangeCallback = std::function<void(EmulationState, EmulationState)>;
    using InstructionCallback = std::function<void(const NeuralInstruction&)>;
    
    void setStateChangeCallback(StateChangeCallback callback);
    void setInstructionCallback(InstructionCallback callback);

private:
    // Core components
    std::unique_ptr<NeuralCPU> neural_cpu_;
    std::unique_ptr<MemoryManager> memory_manager_;
    std::unique_ptr<VisualizationEngine> viz_engine_;
    
    // Emulation state
    EmulationState state_;
    EmulationMode emulation_mode_;
    
    // Program execution
    std::vector<NeuralInstruction> program_;
    size_t pc_;  // Program counter
    bool running_;
    
    // Model data
    std::shared_ptr<ModelCore> current_model_;
    std::string model_path_;
    
    // Configuration
    bool visualization_enabled_;
    std::string boot_ritual_;
    
    // Performance tracking
    Metrics metrics_;
    std::chrono::high_resolution_clock::time_point execution_start_;
    
    // Error handling
    std::string last_error_;
    
    // Callbacks
    StateChangeCallback state_callback_;
    InstructionCallback instruction_callback_;
    
    // Internal methods
    void setState(EmulationState new_state);
    void updateMetrics();
    void logError(const std::string& error);
    bool validateProgram();
    
    // Instruction execution
    bool executeInstruction(const NeuralInstruction& instruction);
    
    // Boot ritual implementations
    void quantumAwakeningRitual();
    void sigilActivationRitual();
    void neuralResurrectionRitual();
};

} // namespace SymbolicAI