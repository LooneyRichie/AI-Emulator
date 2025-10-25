#pragma once

#include <vector>
#include <array>
#include <memory>
#include <unordered_map>
#include <functional>
#include <Eigen/Dense>

#include "emulator_engine.hpp"

namespace SymbolicAI {

/**
 * Neural Register Types
 * Different types of data that can be stored in neural registers
 */
enum class RegisterType {
    SCALAR,      // Single floating-point value
    VECTOR,      // 1D tensor (embeddings, hidden states)
    MATRIX,      // 2D tensor (attention weights, transformations)
    TENSOR_3D,   // 3D tensor (batch, sequence, features)
    TENSOR_4D,   // 4D tensor (batch, heads, sequence, features)
    SYMBOLIC     // Symbolic reference (sigils, glyphs)
};

/**
 * Neural Register
 * Storage unit for neural computation data
 */
class NeuralRegister {
public:
    NeuralRegister(RegisterType type = RegisterType::SCALAR);
    ~NeuralRegister();
    
    // Type management
    RegisterType getType() const { return type_; }
    void setType(RegisterType type);
    
    // Data access - scalars
    void setScalar(float value);
    float getScalar() const;
    
    // Data access - vectors
    void setVector(const Eigen::VectorXf& vector);
    const Eigen::VectorXf& getVector() const;
    
    // Data access - matrices
    void setMatrix(const Eigen::MatrixXf& matrix);
    const Eigen::MatrixXf& getMatrix() const;
    
    // Data access - symbolic
    void setSymbol(const std::string& symbol);
    const std::string& getSymbol() const;
    
    // Metadata
    bool isEmpty() const { return empty_; }
    void clear();
    size_t getMemoryFootprint() const;
    
private:
    RegisterType type_;
    bool empty_;
    
    // Data storage (union-like behavior)
    float scalar_data_;
    std::unique_ptr<Eigen::VectorXf> vector_data_;
    std::unique_ptr<Eigen::MatrixXf> matrix_data_;
    std::string symbol_data_;
    
    void clearData();
};

/**
 * Attention State
 * Captures the complete attention mechanism state
 */
struct AttentionState {
    Eigen::MatrixXf query_matrix;
    Eigen::MatrixXf key_matrix;
    Eigen::MatrixXf value_matrix;
    Eigen::MatrixXf attention_weights;
    Eigen::MatrixXf output_matrix;
    
    // Multi-head attention
    std::vector<Eigen::MatrixXf> head_weights;
    int num_heads;
    int head_dim;
    
    // Symbolic annotations
    std::string attention_pattern;  // e.g., "causal", "bidirectional"
    std::vector<std::string> token_symbols;
    
    void clear();
    size_t getMemoryFootprint() const;
};

/**
 * Neural Processing Unit
 * The heart of the AI emulation - executes NISA instructions
 */
class NeuralCPU {
public:
    static constexpr size_t NUM_REGISTERS = 256;
    static constexpr size_t STACK_SIZE = 1024;
    
    NeuralCPU();
    ~NeuralCPU();
    
    // Lifecycle
    bool initialize();
    void reset();
    void shutdown();
    
    // Instruction execution
    bool executeInstruction(const NeuralInstruction& instruction);
    
    // Register access
    NeuralRegister& getRegister(uint32_t index);
    const NeuralRegister& getRegister(uint32_t index) const;
    void setRegister(uint32_t index, const NeuralRegister& value);
    
    // Special registers
    uint32_t getProgramCounter() const { return pc_; }
    void setProgramCounter(uint32_t pc) { pc_ = pc; }
    
    uint32_t getStackPointer() const { return sp_; }
    void pushStack(const NeuralRegister& value);
    NeuralRegister popStack();
    
    // Attention system
    void setAttentionState(const AttentionState& state);
    const AttentionState& getAttentionState() const { return attention_state_; }
    
    // Symbolic operations
    void loadSigil(const std::string& sigil_path, uint32_t dest_reg);
    void applyQuantumKey(const std::string& key, uint32_t reg);
    void invokeRitual(const std::string& ritual_name);
    
    // Performance counters
    struct CPUMetrics {
        uint64_t instructions_executed{0};
        uint64_t memory_operations{0};
        uint64_t neural_operations{0};
        uint64_t symbolic_operations{0};
        std::chrono::microseconds total_time{0};
    };
    
    const CPUMetrics& getMetrics() const { return metrics_; }
    void resetMetrics();
    
    // Event callbacks for visualization
    using InstructionExecutedCallback = std::function<void(const NeuralInstruction&)>;
    using RegisterChangedCallback = std::function<void(uint32_t, const NeuralRegister&)>;
    using AttentionComputedCallback = std::function<void(const AttentionState&)>;
    
    void setInstructionExecutedCallback(InstructionExecutedCallback callback);
    void setRegisterChangedCallback(RegisterChangedCallback callback);
    void setAttentionComputedCallback(AttentionComputedCallback callback);

private:
    // Core state
    std::array<NeuralRegister, NUM_REGISTERS> registers_;
    std::array<NeuralRegister, STACK_SIZE> stack_;
    uint32_t pc_;  // Program counter
    uint32_t sp_;  // Stack pointer
    
    // Attention mechanism state
    AttentionState attention_state_;
    
    // Performance tracking
    CPUMetrics metrics_;
    std::chrono::high_resolution_clock::time_point instruction_start_;
    
    // Callbacks
    InstructionExecutedCallback instruction_callback_;
    RegisterChangedCallback register_callback_;
    AttentionComputedCallback attention_callback_;
    
    // Instruction handlers
    bool handleMemoryOperation(const NeuralInstruction& instruction);
    bool handleNeuralOperation(const NeuralInstruction& instruction);
    bool handleFlowControl(const NeuralInstruction& instruction);
    bool handleSymbolicOperation(const NeuralInstruction& instruction);
    bool handleVisualization(const NeuralInstruction& instruction);
    
    // Neural operation implementations
    void executeEmbedding(uint32_t token_reg, uint32_t embedding_reg, uint32_t dest_reg);
    void executeAttention(uint32_t query_reg, uint32_t key_reg, uint32_t value_reg, uint32_t dest_reg);
    void executeFeedforward(uint32_t input_reg, uint32_t weight_reg, uint32_t dest_reg);
    void executeLayerNorm(uint32_t input_reg, uint32_t dest_reg);
    void executeActivation(uint32_t input_reg, uint32_t dest_reg, const std::string& activation_type);
    
    // Utility methods
    void updateMetrics();
    bool validateRegisterIndex(uint32_t index) const;
    void notifyRegisterChanged(uint32_t index);
    
    // Mathematical operations
    Eigen::MatrixXf computeAttentionWeights(const Eigen::MatrixXf& query,
                                           const Eigen::MatrixXf& key);
    Eigen::MatrixXf applySoftmax(const Eigen::MatrixXf& input);
    Eigen::VectorXf applyLayerNormalization(const Eigen::VectorXf& input);
};

} // namespace SymbolicAI