#pragma once

#include <memory>
#include <vector>
#include <string>
#include <chrono>
#include <functional>
#include <unordered_map>
#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <Eigen/Dense>

#include "../core/emulator_engine.hpp"
#include "../core/neural_cpu.hpp"

namespace SymbolicAI {

/**
 * Visualization Primitives
 */
struct Point3D {
    float x, y, z;
    Point3D(float x_ = 0, float y_ = 0, float z_ = 0) : x(x_), y(y_), z(z_) {}
};

struct Color {
    float r, g, b, a;
    Color(float r_ = 1, float g_ = 1, float b_ = 1, float a_ = 1) : r(r_), g(g_), b(b_), a(a_) {}
};

/**
 * Token Visualization Node
 */
struct TokenNode {
    std::string token;
    Point3D position;
    Color color;
    float size;
    float activation_strength;
    std::vector<std::string> symbolic_properties;
    std::chrono::steady_clock::time_point creation_time;
    
    TokenNode(const std::string& tok = "") 
        : token(tok), size(1.0f), activation_strength(0.0f),
          creation_time(std::chrono::steady_clock::now()) {}
};

/**
 * Attention Flow Connection
 */
struct AttentionFlow {
    size_t from_token_idx;
    size_t to_token_idx;
    float weight;
    Color flow_color;
    std::string attention_head;
    int layer_index;
    bool is_active;
    
    AttentionFlow(size_t from = 0, size_t to = 0, float w = 0.0f)
        : from_token_idx(from), to_token_idx(to), weight(w), 
          layer_index(0), is_active(true) {}
};

/**
 * Neural Layer Visualization
 */
struct LayerVisualization {
    std::string name;
    Point3D center_position;
    std::vector<Point3D> neuron_positions;
    std::vector<float> activation_levels;
    Color layer_color;
    float transparency;
    bool visible;
    
    LayerVisualization(const std::string& n = "") 
        : name(n), transparency(0.8f), visible(true) {}
};

/**
 * Boot Ritual Animation State
 */
struct RitualState {
    enum Phase {
        INITIALIZATION,
        SIGIL_MANIFESTATION,
        QUANTUM_ALIGNMENT,
        NEURAL_AWAKENING,
        COMPLETION
    };
    
    Phase current_phase;
    float phase_progress;  // 0.0 to 1.0
    std::chrono::steady_clock::time_point phase_start;
    std::vector<std::string> active_glyphs;
    Color ambient_energy;
    float energy_intensity;
    
    RitualState() : current_phase(INITIALIZATION), phase_progress(0.0f), 
                   energy_intensity(0.0f), 
                   phase_start(std::chrono::steady_clock::now()) {}
};

/**
 * Token Flow Visualizer
 * Real-time visualization of token processing through the neural network
 */
class TokenFlowVisualizer {
public:
    TokenFlowVisualizer();
    ~TokenFlowVisualizer();
    
    // Lifecycle
    bool initialize(int window_width = 1920, int window_height = 1080);
    void shutdown();
    
    // Token management
    void addToken(const std::string& token, const Point3D& position = Point3D());
    void updateToken(size_t token_idx, float activation, const Color& color);
    void removeToken(size_t token_idx);
    void clearTokens();
    
    // Attention flow visualization
    void addAttentionFlow(const AttentionFlow& flow);
    void updateAttentionWeights(const Eigen::MatrixXf& attention_matrix, int layer_idx);
    void clearAttentionFlows();
    
    // Layer visualization
    void addLayer(const LayerVisualization& layer);
    void updateLayerActivations(const std::string& layer_name, 
                               const std::vector<float>& activations);
    
    // Animation and rendering
    void render();
    void update(float delta_time);
    bool shouldClose() const;
    
    // Camera controls
    void setCamera(const Point3D& position, const Point3D& target, const Point3D& up);
    void rotateCamera(float yaw_delta, float pitch_delta);
    void zoomCamera(float zoom_delta);
    
    // Visual effects
    void setAmbientLighting(const Color& color, float intensity);
    void enableParticleEffects(bool enable = true);
    void setBackgroundColor(const Color& color);
    
    // Event handling
    using TokenClickCallback = std::function<void(size_t)>;
    using LayerClickCallback = std::function<void(const std::string&)>;
    
    void setTokenClickCallback(TokenClickCallback callback);
    void setLayerClickCallback(LayerClickCallback callback);
    
    // Configuration
    struct VisualizerConfig {
        bool show_token_labels = true;
        bool show_attention_flows = true;
        bool show_layer_boundaries = true;
        bool animate_token_flow = true;
        float token_movement_speed = 2.0f;
        float attention_flow_speed = 5.0f;
        Color default_token_color{0.7f, 0.9f, 1.0f, 1.0f};
        Color attention_flow_color{1.0f, 0.4f, 0.6f, 0.8f};
    };
    
    void setConfig(const VisualizerConfig& config);
    const VisualizerConfig& getConfig() const { return config_; }

private:
    // Rendering state
    GLFWwindow* window_;
    int window_width_, window_height_;
    
    // Visualization data
    std::vector<TokenNode> tokens_;
    std::vector<AttentionFlow> attention_flows_;
    std::vector<LayerVisualization> layers_;
    
    // Camera system
    Point3D camera_position_;
    Point3D camera_target_;
    Point3D camera_up_;
    float camera_yaw_, camera_pitch_;
    float camera_distance_;
    
    // Rendering configuration
    VisualizerConfig config_;
    Color background_color_;
    Color ambient_light_;
    float ambient_intensity_;
    
    // Animation state
    std::chrono::steady_clock::time_point last_update_;
    
    // Event handling
    TokenClickCallback token_click_callback_;
    LayerClickCallback layer_click_callback_;
    
    // OpenGL resources
    GLuint shader_program_;
    GLuint vertex_buffer_;
    GLuint vertex_array_;
    
    // Internal methods
    void setupOpenGL();
    void setupShaders();
    void handleInput();
    void renderTokens();
    void renderAttentionFlows();
    void renderLayers();
    void renderUI();
    
    // Math utilities
    Point3D screenToWorld(float screen_x, float screen_y);
    size_t findTokenAtPosition(const Point3D& world_pos);
    
    // GLFW callbacks
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void scrollCallback(GLFWwindow* window, double xoffset, double yoffset);
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
};

/**
 * Boot Ritual Visualizer
 * Cinematic visualization of model loading and initialization
 */
class BootRitualVisualizer {
public:
    BootRitualVisualizer();
    ~BootRitualVisualizer();
    
    // Ritual execution
    void executeRitual(const std::string& ritual_name);
    bool isRitualActive() const { return ritual_active_; }
    void updateRitual(float delta_time);
    void renderRitual();
    
    // Ritual types
    void quantumAwakeningRitual();
    void sigilActivationRitual();
    void neuralResurrectionRitual();
    void customRitual(const std::string& ritual_script);
    
    // Visual effects
    void spawnSigil(const std::string& sigil_symbol, const Point3D& position, float scale = 1.0f);
    void createEnergyField(const Point3D& center, float radius, const Color& color);
    void manifestGlyph(const std::string& glyph, const Point3D& position);
    
    // Animation control
    void setRitualSpeed(float speed_multiplier);
    void skipToPhase(RitualState::Phase phase);
    void pauseRitual();
    void resumeRitual();
    
    // Audio integration (placeholder for future implementation)
    void playRitualSound(const std::string& sound_name);
    void setAmbientDrone(const std::string& drone_type);

private:
    RitualState ritual_state_;
    bool ritual_active_;
    float ritual_speed_;
    
    // Visual elements
    std::vector<std::string> active_sigils_;
    std::vector<Point3D> energy_nodes_;
    Color current_ambiance_;
    
    // Animation timelines
    std::unordered_map<std::string, std::vector<float>> animation_keyframes_;
    
    // Ritual implementations
    void updateQuantumAwakening(float delta_time);
    void updateSigilActivation(float delta_time);
    void updateNeuralResurrection(float delta_time);
    
    // Rendering methods
    void renderSigils();
    void renderEnergyFields();
    void renderQuantumEffects();
    
    // Effect generation
    void generateParticleSystem(const Point3D& origin, const Color& color, int count);
    void createLightningEffect(const Point3D& start, const Point3D& end);
    void pulsateAmbientLight(const Color& target_color, float duration);
};

} // namespace SymbolicAI