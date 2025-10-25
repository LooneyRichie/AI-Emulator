#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <chrono>

#include "core/emulator_engine.hpp"
#include "models/model_loader.hpp"
#include "visualization/token_flow_viz.hpp"
#include "security/sigil_encryption.hpp"

using namespace SymbolicAI;

/**
 * ASCII Art Banner
 */
void printBanner() {
    std::cout << R"(
    ███████╗██╗   ██╗███╗   ███╗██████╗  ██████╗ ██╗     ██╗ ██████╗
    ██╔════╝╚██╗ ██╔╝████╗ ████║██╔══██╗██╔═══██╗██║     ██║██╔════╝
    ███████╗ ╚████╔╝ ██╔████╔██║██████╔╝██║   ██║██║     ██║██║     
    ╚════██║  ╚██╔╝  ██║╚██╔╝██║██╔══██╗██║   ██║██║     ██║██║     
    ███████║   ██║   ██║ ╚═╝ ██║██████╔╝╚██████╔╝███████╗██║╚██████╗
    ╚══════╝   ╚═╝   ╚═╝     ╚═╝╚═════╝  ╚═════╝ ╚══════╝╚═╝ ╚═════╝
                                                                      
         ╔═╗╦  ╔═╗╔╦╗╦ ╦╦  ╔═╗╔╦╗╔═╗╦═╗                              
         ║╣ ║║║╚═╗ ║ ║ ║║  ╠═╣ ║ ║╣ ╠╦╝                              
         ╚═╝╩ ╩╚═╝ ╩ ╚═╝╩═╝╩ ╩ ╩ ╚═╝╩╚═                              
                                                                      
    )" << std::endl;
    
    std::cout << "═══════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "  The First True AI Emulation Engine" << std::endl;
    std::cout << "  Perfect Neural Fidelity • Quantum Security • Symbolic Vision" << std::endl;
    std::cout << "═══════════════════════════════════════════════════════════════" << std::endl;
}

/**
 * Interactive Demo Functions
 */
void demoTokenFlowVisualization() {
    std::cout << "\n🌊 Token Flow Visualization Demo" << std::endl;
    std::cout << "────────────────────────────────────────" << std::endl;
    
    TokenFlowVisualizer visualizer;
    if (!visualizer.initialize(1280, 720)) {
        std::cout << "❌ Failed to initialize visualizer" << std::endl;
        return;
    }
    
    // Add sample tokens
    visualizer.addToken("Hello", Point3D(-2, 0, 0));
    visualizer.addToken("world", Point3D(0, 0, 0));
    visualizer.addToken("!", Point3D(2, 0, 0));
    
    // Create attention flows
    AttentionFlow flow1(0, 1, 0.8f);
    flow1.attention_head = "head_0";
    flow1.flow_color = Color(1.0f, 0.4f, 0.6f, 0.8f);
    visualizer.addAttentionFlow(flow1);
    
    AttentionFlow flow2(1, 2, 0.6f);
    flow2.attention_head = "head_1";  
    flow2.flow_color = Color(0.4f, 0.8f, 1.0f, 0.8f);
    visualizer.addAttentionFlow(flow2);
    
    std::cout << "✨ Visualization running... Press ESC or close window to exit" << std::endl;
    
    auto start_time = std::chrono::steady_clock::now();
    while (!visualizer.shouldClose()) {
        auto current_time = std::chrono::steady_clock::now();
        auto delta = std::chrono::duration<float>(current_time - start_time).count();
        
        // Animate token colors based on time
        visualizer.updateToken(0, std::sin(delta) * 0.5f + 0.5f, 
                              Color(1.0f, 0.5f + std::sin(delta) * 0.3f, 0.7f, 1.0f));
        visualizer.updateToken(1, std::cos(delta * 1.5f) * 0.5f + 0.5f,
                              Color(0.7f, 1.0f, 0.5f + std::cos(delta) * 0.3f, 1.0f));
        visualizer.updateToken(2, std::sin(delta * 2.0f) * 0.5f + 0.5f,
                              Color(0.5f + std::sin(delta * 0.8f) * 0.3f, 0.7f, 1.0f, 1.0f));
        
        visualizer.update(0.016f); // ~60 FPS
        visualizer.render();
    }
    
    visualizer.shutdown();
    std::cout << "🎬 Visualization demo completed" << std::endl;
}

void demoBootRitual() {
    std::cout << "\n🔮 Boot Ritual Demo" << std::endl;
    std::cout << "────────────────────────────────────────" << std::endl;
    
    BootRitualVisualizer ritual_viz;
    
    std::cout << "⚡ Executing Quantum Awakening Ritual..." << std::endl;
    ritual_viz.executeRitual("quantum_awakening");
    
    // Simulate ritual progression
    for (int i = 0; i < 100; ++i) {
        ritual_viz.updateRitual(0.1f);
        if (!ritual_viz.isRitualActive()) break;
        
        // Print progress dots
        if (i % 10 == 0) std::cout << "∴ ";
        std::cout.flush();
        
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    
    std::cout << "\n✨ Ritual completed! Neural pathways awakened." << std::endl;
}

void demoSigilEncryption() {
    std::cout << "\n🛡️  Sigil Encryption Demo" << std::endl;
    std::cout << "────────────────────────────────────────" << std::endl;
    
    SigilEncryption sigil_system;
    
    // Create protection sigil
    auto protection_sigil = sigil_system.createSigil(SigilType::PROTECTION, "∴◊∞◊∴");
    std::cout << "🔒 Created protection sigil: " << protection_sigil.getSymbol() << std::endl;
    
    // Test message
    std::string secret_message = "The neural pathways are encrypted with quantum sigils";
    std::cout << "📝 Original message: \"" << secret_message << "\"" << std::endl;
    
    // Encrypt
    std::string encrypted = sigil_system.encryptText(secret_message, protection_sigil.getName());
    std::cout << "🔐 Encrypted: " << encrypted.substr(0, 40) << "..." << std::endl;
    
    // Decrypt
    std::string decrypted = sigil_system.decryptText(encrypted, protection_sigil.getName());
    std::cout << "🔓 Decrypted: \"" << decrypted << "\"" << std::endl;
    
    // Verify integrity
    bool integrity_check = (secret_message == decrypted);
    std::cout << (integrity_check ? "✅ Integrity verified!" : "❌ Integrity compromised!") << std::endl;
}

void demoTransformerEmulation() {
    std::cout << "\n🧠 Transformer Model Emulation Demo" << std::endl;
    std::cout << "────────────────────────────────────────" << std::endl;
    
    // Initialize emulator
    EmulatorEngine emulator;
    if (!emulator.initialize()) {
        std::cout << "❌ Failed to initialize emulator engine" << std::endl;
        return;
    }
    
    // Create a mini transformer model
    TransformerModel::Config config;
    config.num_layers = 2;
    config.hidden_size = 128;
    config.num_heads = 4;
    config.vocab_size = 1000;
    config.model_sigil = "∴∞∴";
    
    auto transformer = std::make_shared<TransformerModel>("mini_gpt", config);
    std::cout << "🏗️  Created mini transformer: " << transformer->getName() << std::endl;
    std::cout << "   Layers: " << config.num_layers << ", Hidden: " << config.hidden_size << std::endl;
    
    // Set boot ritual
    emulator.setBootRitual("quantum_awakening");
    emulator.executeBootRitual();
    
    // Enable visualization
    emulator.enableVisualization(true);
    emulator.setEmulationMode(EmulationMode::STEP_BY_STEP);
    
    // Process sample text
    std::string input_text = "Hello symbolic world";
    std::cout << "💭 Processing: \"" << input_text << "\"" << std::endl;
    
    emulator.feedInput(input_text);
    
    // Step through execution
    std::cout << "🔄 Stepping through neural execution..." << std::endl;
    for (int step = 0; step < 10; ++step) {
        emulator.step();
        auto metrics = emulator.getMetrics();
        std::cout << "   Step " << (step + 1) << ": " 
                  << metrics.instructions_executed << " instructions executed" << std::endl;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    
    // Get output
    std::string output = emulator.getOutput();
    std::cout << "🎯 Emulation output: \"" << output << "\"" << std::endl;
    
    // Display final metrics
    auto final_metrics = emulator.getMetrics();
    std::cout << "\n📊 Final Metrics:" << std::endl;
    std::cout << "   Instructions executed: " << final_metrics.instructions_executed << std::endl;
    std::cout << "   Tokens processed: " << final_metrics.tokens_processed << std::endl;
    std::cout << "   Execution time: " << final_metrics.execution_time.count() << " μs" << std::endl;
    std::cout << "   Memory usage: " << final_metrics.memory_usage_bytes << " bytes" << std::endl;
    
    emulator.shutdown();
}

/**
 * Interactive Menu System
 */
void showMenu() {
    std::cout << "\n🎮 Symbolic AI Emulator - Interactive Demos" << std::endl;
    std::cout << "════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "1. 🌊 Token Flow Visualization" << std::endl;
    std::cout << "2. 🔮 Boot Ritual Animation" << std::endl;
    std::cout << "3. 🛡️  Sigil Encryption System" << std::endl;
    std::cout << "4. 🧠 Transformer Emulation" << std::endl;
    std::cout << "5. 📊 Performance Benchmarks" << std::endl;
    std::cout << "6. 🎨 Full Integration Demo" << std::endl;
    std::cout << "0. 🚪 Exit" << std::endl;
    std::cout << "════════════════════════════════════════════════════════════" << std::endl;
    std::cout << "Enter your choice: ";
}

/**
 * Main Entry Point
 */
int main(int argc, char* argv[]) {
    printBanner();
    
    // Command line arguments support
    if (argc > 1) {
        std::string command = argv[1];
        if (command == "--version") {
            std::cout << "SymbolicAI Emulator v1.0.0" << std::endl;
            return 0;
        } else if (command == "--help") {
            std::cout << "Usage: symbolic_emulator [options]" << std::endl;
            std::cout << "Options:" << std::endl;
            std::cout << "  --version    Show version information" << std::endl;
            std::cout << "  --help       Show this help message" << std::endl;
            std::cout << "  --benchmark  Run performance benchmarks" << std::endl;
            std::cout << "  --demo <n>   Run specific demo (1-6)" << std::endl;
            return 0;
        } else if (command == "--benchmark") {
            // TODO: Implement benchmark suite
            std::cout << "🏃‍♂️ Performance benchmarks not yet implemented" << std::endl;
            return 0;
        } else if (command == "--demo" && argc > 2) {
            int demo_num = std::atoi(argv[2]);
            switch (demo_num) {
                case 1: demoTokenFlowVisualization(); break;
                case 2: demoBootRitual(); break;
                case 3: demoSigilEncryption(); break;
                case 4: demoTransformerEmulation(); break;
                default:
                    std::cout << "❌ Invalid demo number. Use 1-4." << std::endl;
                    return 1;
            }
            return 0;
        }
    }
    
    // Interactive mode
    int choice;
    do {
        showMenu();
        std::cin >> choice;
        
        std::cout << std::endl;
        
        switch (choice) {
            case 1:
                demoTokenFlowVisualization();
                break;
            case 2:
                demoBootRitual();
                break;
            case 3:
                demoSigilEncryption();
                break;
            case 4:
                demoTransformerEmulation();
                break;
            case 5:
                std::cout << "🏃‍♂️ Performance benchmarks not yet implemented" << std::endl;
                break;
            case 6:
                std::cout << "🎨 Full integration demo not yet implemented" << std::endl;
                // TODO: Implement full demo with all systems
                break;
            case 0:
                std::cout << "👋 Farewell, neural architect. The sigils await your return." << std::endl;
                break;
            default:
                std::cout << "❌ Invalid choice. Please select 0-6." << std::endl;
                break;
        }
        
        if (choice != 0) {
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }
        
    } while (choice != 0);
    
    return 0;
}