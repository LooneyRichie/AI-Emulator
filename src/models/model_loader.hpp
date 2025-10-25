#pragma once

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>
#include <Eigen/Dense>

#include "../core/emulator_engine.hpp"

namespace SymbolicAI {

/**
 * Model Architecture Types
 */
enum class ModelArchitecture {
    TRANSFORMER,
    CNN,
    RNN,
    DIFFUSION,
    CUSTOM_GLYPH
};

/**
 * Layer Types in Neural Networks
 */
enum class LayerType {
    EMBEDDING,
    ATTENTION,
    FEEDFORWARD,
    LAYER_NORM,
    ACTIVATION,
    DROPOUT,
    RESIDUAL,
    POSITIONAL_ENCODING,
    SYMBOLIC_GLYPH
};

/**
 * Abstract Layer Interface
 */
class Layer {
public:
    Layer(LayerType type, const std::string& name);
    virtual ~Layer() = default;
    
    // Core functionality
    virtual std::vector<NeuralInstruction> compile() = 0;
    virtual size_t getParameterCount() const = 0;
    virtual size_t getMemoryRequirement() const = 0;
    
    // Metadata
    LayerType getType() const { return type_; }
    const std::string& getName() const { return name_; }
    void setName(const std::string& name) { name_ = name; }
    
    // Symbolic properties
    void setSymbolicAnnotation(const std::string& annotation);
    const std::string& getSymbolicAnnotation() const { return symbolic_annotation_; }

protected:
    LayerType type_;
    std::string name_;
    std::string symbolic_annotation_;
};

/**
 * Transformer Attention Layer
 */
class AttentionLayer : public Layer {
public:
    struct Config {
        int hidden_size = 512;
        int num_heads = 8;
        int head_dim = 64;
        bool causal_mask = false;
        float dropout_rate = 0.1f;
        std::string attention_pattern = "full";  // "full", "causal", "sparse"
    };
    
    AttentionLayer(const std::string& name, const Config& config);
    
    std::vector<NeuralInstruction> compile() override;
    size_t getParameterCount() const override;
    size_t getMemoryRequirement() const override;
    
    const Config& getConfig() const { return config_; }
    void setConfig(const Config& config) { config_ = config; }

private:
    Config config_;
    
    // Weight matrices (compiled to register addresses)
    uint32_t query_weights_reg_;
    uint32_t key_weights_reg_;
    uint32_t value_weights_reg_;
    uint32_t output_weights_reg_;
};

/**
 * Feed Forward Layer
 */
class FeedForwardLayer : public Layer {
public:
    struct Config {
        int input_dim = 512;
        int hidden_dim = 2048;
        int output_dim = 512;
        std::string activation = "gelu";
        float dropout_rate = 0.1f;
        bool use_bias = true;
    };
    
    FeedForwardLayer(const std::string& name, const Config& config);
    
    std::vector<NeuralInstruction> compile() override;
    size_t getParameterCount() const override;
    size_t getMemoryRequirement() const override;

private:
    Config config_;
    uint32_t weight1_reg_;
    uint32_t weight2_reg_;
    uint32_t bias1_reg_;
    uint32_t bias2_reg_;
};

/**
 * Embedding Layer
 */
class EmbeddingLayer : public Layer {
public:
    struct Config {
        int vocab_size = 50257;
        int embedding_dim = 512;
        int max_sequence_length = 2048;
        bool use_positional_encoding = true;
        std::string encoding_type = "learned";  // "learned", "sinusoidal", "rotary"
    };
    
    EmbeddingLayer(const std::string& name, const Config& config);
    
    std::vector<NeuralInstruction> compile() override;
    size_t getParameterCount() const override;
    size_t getMemoryRequirement() const override;
    
    // Token to embedding mapping
    void loadVocabulary(const std::unordered_map<std::string, int>& vocab);
    int tokenToId(const std::string& token) const;
    std::string idToToken(int id) const;

private:
    Config config_;
    uint32_t embedding_weights_reg_;
    uint32_t positional_weights_reg_;
    
    std::unordered_map<std::string, int> token_to_id_;
    std::vector<std::string> id_to_token_;
};

/**
 * Abstract Model Core
 */
class ModelCore {
public:
    ModelCore(ModelArchitecture arch, const std::string& name);
    virtual ~ModelCore() = default;
    
    // Core functionality
    virtual bool loadFromFile(const std::string& path) = 0;
    virtual std::vector<NeuralInstruction> compile() = 0;
    virtual bool validate() const = 0;
    
    // Model information
    ModelArchitecture getArchitecture() const { return architecture_; }
    const std::string& getName() const { return name_; }
    size_t getLayerCount() const { return layers_.size(); }
    
    // Layer management
    void addLayer(std::shared_ptr<Layer> layer);
    std::shared_ptr<Layer> getLayer(size_t index) const;
    std::shared_ptr<Layer> getLayer(const std::string& name) const;
    
    // Model metadata
    struct ModelInfo {
        std::string version;
        std::string description;
        size_t total_parameters;
        size_t memory_requirement;
        std::vector<std::string> input_names;
        std::vector<std::string> output_names;
        std::unordered_map<std::string, std::string> metadata;
    };
    
    const ModelInfo& getInfo() const { return info_; }
    void setInfo(const ModelInfo& info) { info_ = info; }
    
    // Symbolic integration
    void setSymbolicMapping(const std::string& layer_name, const std::string& symbol);
    std::string getSymbolicMapping(const std::string& layer_name) const;
    
    // Boot ritual integration
    void setBootRitual(const std::string& ritual);
    const std::string& getBootRitual() const { return boot_ritual_; }

protected:
    ModelArchitecture architecture_;
    std::string name_;
    std::vector<std::shared_ptr<Layer>> layers_;
    ModelInfo info_;
    
    // Symbolic properties
    std::unordered_map<std::string, std::string> symbolic_mappings_;
    std::string boot_ritual_;
    
    // Compilation helpers
    uint32_t allocateRegister();
    void resetRegisterAllocator();

private:
    uint32_t next_register_id_;
};

/**
 * Transformer Model Implementation
 */
class TransformerModel : public ModelCore {
public:
    struct Config {
        int num_layers = 12;
        int hidden_size = 512;
        int num_heads = 8;
        int intermediate_size = 2048;
        int vocab_size = 50257;
        int max_position_embeddings = 2048;
        std::string activation = "gelu";
        float dropout_rate = 0.1f;
        bool use_causal_mask = true;
        
        // Symbolic configuration
        std::string model_sigil = "∴";  // Transformer sigil
        std::vector<std::string> layer_glyphs;
    };
    
    TransformerModel(const std::string& name, const Config& config);
    
    bool loadFromFile(const std::string& path) override;
    std::vector<NeuralInstruction> compile() override;
    bool validate() const override;
    
    // Transformer-specific methods
    const Config& getConfig() const { return config_; }
    void setConfig(const Config& config);
    
    // Token processing
    std::vector<int> tokenize(const std::string& text);
    std::string detokenize(const std::vector<int>& tokens);

private:
    Config config_;
    
    void initializeDefaultLayers();
    std::vector<NeuralInstruction> compileTransformerBlock(int block_index);
};

/**
 * Custom Glyph Model
 * For user-defined symbolic AI architectures
 */
class GlyphModel : public ModelCore {
public:
    GlyphModel(const std::string& name);
    
    bool loadFromFile(const std::string& path) override;
    std::vector<NeuralInstruction> compile() override;
    bool validate() const override;
    
    // Glyph-specific functionality
    void defineGlyph(const std::string& name, const std::vector<NeuralInstruction>& instructions);
    void invokeGlyph(const std::string& name, const std::vector<uint32_t>& input_regs);
    
    // Symbolic computation
    void setSymbolicRules(const std::unordered_map<std::string, std::string>& rules);
    std::string applySymbolicTransformation(const std::string& input);

private:
    std::unordered_map<std::string, std::vector<NeuralInstruction>> glyphs_;
    std::unordered_map<std::string, std::string> symbolic_rules_;
};

} // namespace SymbolicAI