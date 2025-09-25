#include <iostream>
#include <cassert>
#include <sstream>
#include <iomanip>
#include <string>
#include <limits>
#include "alu.hpp"

// Utility functions for number conversion
static std::string to_hex(uint16_t x) {
    std::ostringstream os;
    os << "0x" << std::hex << std::uppercase << std::setw(4) << std::setfill('0') << x;
    return os.str();
}

static std::string to_bin(uint16_t x) {
    std::string s = "0b";
    for(int i = 15; i >= 0; --i) {
        s += (x & (1 << i)) ? '1' : '0';
        if(i % 4 == 0 && i > 0) s += '_'; // Add separators for readability
    }
    return s;
}

static int16_t to_signed(uint16_t x) {
    return static_cast<int16_t>(x);
}

static uint16_t parse_number(const std::string& s) {
    if (s.empty()) throw std::invalid_argument("Empty input");
    
    if (s.rfind("0x", 0) == 0 || s.rfind("0X", 0) == 0) {
        return static_cast<uint16_t>(std::stoul(s, nullptr, 16));
    } else if (s.rfind("0b", 0) == 0 || s.rfind("0B", 0) == 0) {
        uint16_t v = 0;
        for (size_t i = 2; i < s.length(); ++i) {
            char c = s[i];
            if (c == '_') continue; // Skip separators
            if (c != '0' && c != '1') throw std::invalid_argument("Invalid binary digit");
            v = (v << 1) | (c == '1');
        }
        return v;
    } else {
        // Handle signed decimal input
        long val = std::stol(s, nullptr, 10);
        if (val < -32768 || val > 65535) {
            throw std::out_of_range("Number out of 16-bit range");
        }
        return static_cast<uint16_t>(val);
    }
}

static void print_flags(const ALUFlags& flags) {
    std::cout << "Flags: ";
    std::cout << "Z=" << (flags.Z ? '1' : '0') << " ";
    std::cout << "N=" << (flags.N ? '1' : '0') << " ";
    std::cout << "C=" << (flags.C ? '1' : '0') << " ";
    std::cout << "V=" << (flags.V ? '1' : '0') << std::endl;
}

static void print_number_representations(uint16_t value) {
    std::cout << "\nNumber Representations:\n";
    std::cout << "  Unsigned decimal: " << value << std::endl;
    std::cout << "  Signed decimal:   " << to_signed(value) << std::endl;
    std::cout << "  Hexadecimal:      " << to_hex(value) << std::endl;
    std::cout << "  Binary:           " << to_bin(value) << std::endl;
}

void comprehensive_tests() {
    std::cout << "=== Running Comprehensive ALU Tests ===\n\n";
    
    // Test addition
    std::cout << "--- Addition Tests ---\n";
    auto [r1, f1] = ALU::add(0x7FFF, 0x0001); // Overflow case
    std::cout << "0x7FFF + 0x0001 = " << to_hex(r1) << " ";
    print_flags(f1);
    assert(r1 == 0x8000 && f1.V && f1.N && !f1.Z && !f1.C);
    
    auto [r2, f2] = ALU::add(0xFFFF, 0x0001); // Carry case
    std::cout << "0xFFFF + 0x0001 = " << to_hex(r2) << " ";
    print_flags(f2);
    assert(r2 == 0x0000 && f2.C && f2.Z && !f2.N && !f2.V);
    
    // Test subtraction
    std::cout << "\n--- Subtraction Tests ---\n";
    auto [r3, f3] = ALU::sub(0x0000, 0x0001); // Borrow case
    std::cout << "0x0000 - 0x0001 = " << to_hex(r3) << " ";
    print_flags(f3);
    assert(r3 == 0xFFFF && !f3.C && f3.N);
    
    auto [r4, f4] = ALU::sub(0x8000, 0x0001); // Overflow case
    std::cout << "0x8000 - 0x0001 = " << to_hex(r4) << " ";
    print_flags(f4);
    assert(r4 == 0x7FFF && f4.C && !f4.N && f4.V);
    
    // Test logical operations
    std::cout << "\n--- Logical Operations Tests ---\n";
    auto [r5, f5] = ALU::logic_and(0xF0F0, 0x0F0F);
    std::cout << "0xF0F0 AND 0x0F0F = " << to_hex(r5) << " ";
    print_flags(f5);
    assert(r5 == 0x0000 && f5.Z);
    
    auto [r6, f6] = ALU::logic_or(0xF000, 0x000F);
    std::cout << "0xF000 OR  0x000F = " << to_hex(r6) << " ";
    print_flags(f6);
    assert(r6 == 0xF00F && f6.N);
    
    auto [r7, f7] = ALU::logic_xor(0xFFFF, 0xFFFF);
    std::cout << "0xFFFF XOR 0xFFFF = " << to_hex(r7) << " ";
    print_flags(f7);
    assert(r7 == 0x0000 && f7.Z);
    
    auto [r8, f8] = ALU::logic_not(0x0000);
    std::cout << "NOT 0x0000        = " << to_hex(r8) << " ";
    print_flags(f8);
    assert(r8 == 0xFFFF && f8.N);
    
    // Test shift operations
    std::cout << "\n--- Shift Operations Tests ---\n";
    auto [r9, f9] = ALU::shl(0x8000, 1);
    std::cout << "0x8000 << 1       = " << to_hex(r9) << " ";
    print_flags(f9);
    assert(r9 == 0x0000 && f9.C && f9.Z);
    
    auto [r10, f10] = ALU::shr(0x0001, 1);
    std::cout << "0x0001 >> 1       = " << to_hex(r10) << " ";
    print_flags(f10);
    assert(r10 == 0x0000 && f10.C && f10.Z);
    
    // Test comparison
    std::cout << "\n--- Comparison Tests ---\n";
    auto [r11, f11] = ALU::cmp(0x1234, 0x1234);
    std::cout << "CMP 0x1234, 0x1234 ";
    print_flags(f11);
    assert(f11.Z && f11.C); // Equal numbers
    
    auto [r12, f12] = ALU::cmp(0x1000, 0x2000);
    std::cout << "CMP 0x1000, 0x2000 ";
    print_flags(f12);
    assert(!f12.C && f12.N); // First < Second
    
    std::cout << "\n✅ All tests passed!\n\n";
}

void interactive_mode() {
    std::cout << "\n=== Interactive ALU Calculator ===\n";
    std::cout << "Commands:\n";
    std::cout << "  conv <number>           - Show number representations\n";
    std::cout << "  add <a> <b>            - Addition\n";
    std::cout << "  sub <a> <b>            - Subtraction\n";
    std::cout << "  and <a> <b>            - Bitwise AND\n";
    std::cout << "  or <a> <b>             - Bitwise OR\n";
    std::cout << "  xor <a> <b>            - Bitwise XOR\n";
    std::cout << "  not <a>                - Bitwise NOT\n";
    std::cout << "  shl <a> <shift>        - Shift left\n";
    std::cout << "  shr <a> <shift>        - Shift right\n";
    std::cout << "  cmp <a> <b>            - Compare\n";
    std::cout << "  quit                   - Exit\n";
    std::cout << "\nNumbers can be decimal, hex (0x...), or binary (0b...)\n\n";
    
    std::string line;
    while (std::cout << "> " && std::getline(std::cin, line)) {
        if (line.empty()) continue;
        if (line == "quit" || line == "exit") break;
        
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        
        try {
            if (cmd == "conv") {
                std::string num_str;
                iss >> num_str;
                uint16_t val = parse_number(num_str);
                print_number_representations(val);
                
            } else if (cmd == "add" || cmd == "sub" || cmd == "and" || cmd == "or" || 
                      cmd == "xor" || cmd == "cmp") {
                std::string a_str, b_str;
                iss >> a_str >> b_str;
                uint16_t a = parse_number(a_str);
                uint16_t b = parse_number(b_str);
                
                std::tuple<uint16_t, ALUFlags> result;
                if (cmd == "add") result = ALU::add(a, b);
                else if (cmd == "sub") result = ALU::sub(a, b);
                else if (cmd == "and") result = ALU::logic_and(a, b);
                else if (cmd == "or") result = ALU::logic_or(a, b);
                else if (cmd == "xor") result = ALU::logic_xor(a, b);
                else if (cmd == "cmp") result = ALU::cmp(a, b);
                
                auto [res, flags] = result;
                std::cout << "Result: " << to_hex(res) << " (" << res << ", " << to_signed(res) << ")\n";
                print_flags(flags);
                
            } else if (cmd == "not") {
                std::string a_str;
                iss >> a_str;
                uint16_t a = parse_number(a_str);
                auto [res, flags] = ALU::logic_not(a);
                std::cout << "Result: " << to_hex(res) << " (" << res << ", " << to_signed(res) << ")\n";
                print_flags(flags);
                
            } else if (cmd == "shl" || cmd == "shr") {
                std::string a_str, sh_str;
                iss >> a_str >> sh_str;
                uint16_t a = parse_number(a_str);
                int shift = std::stoi(sh_str);
                
                auto [res, flags] = (cmd == "shl") ? ALU::shl(a, shift) : ALU::shr(a, shift);
                std::cout << "Result: " << to_hex(res) << " (" << res << ", " << to_signed(res) << ")\n";
                print_flags(flags);
                
            } else {
                std::cout << "Unknown command: " << cmd << std::endl;
            }
            
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << std::endl;
        }
        
        std::cout << std::endl;
    }
}

void simple_converter_mode() {
    std::cout << "Enter number (dec, 0x..., or 0b...): ";
    std::string s;
    if (!std::getline(std::cin, s)) return;
    
    try {
        uint16_t v = parse_number(s);
        print_number_representations(v);
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << std::endl;
    }
}

int main(int argc, char** argv) {
    if (argc > 1) {
        std::string arg = argv[1];
        if (arg == "--test") {
            comprehensive_tests();
            return 0;
        } else if (arg == "--interactive" || arg == "-i") {
            interactive_mode();
            return 0;
        } else if (arg == "--help" || arg == "-h") {
            std::cout << "Usage: " << argv[0] << " [options]\n";
            std::cout << "Options:\n";
            std::cout << "  --test          Run comprehensive tests\n";
            std::cout << "  --interactive   Interactive ALU calculator\n";
            std::cout << "  --help          Show this help\n";
            std::cout << "  (no args)       Simple number converter\n";
            return 0;
        }
    }
    
    simple_converter_mode();
    return 0;
}