#include "../includes/console_app.hpp"
#include <iostream>
#include <cassert>
#include <filesystem>

namespace fs = std::filesystem;

// 1. Test basic initialization and successful destruction
void test_app_init() {
    std::string fname = "test_app1.log";
    {
        ConsoleApp app(fname, LOGGING_INFO::BASIC_INFO);
    } // Thread joins correctly on destruction
    assert(fs::exists(fname) && "File should be created by Logger");
    fs::remove(fname);
    std::cout << "[PASS] 1. test_app_init\n";
}

// 2. Test initialization with a specific directory path
void test_app_init_path() {
    std::string fname = "test_app2.log";
    std::string path = "test_app_dir";
    {
        ConsoleApp app(fname, LOGGING_INFO::BASIC_INFO, path);
    }
    assert(fs::exists(fs::path(path) / fname));
    fs::remove_all(path);
    std::cout << "[PASS] 2. test_app_init_path\n";
}

// 3. Test explicit stop() method functionality
void test_app_stop_method() {
    std::string fname = "test_app3.log";
    ConsoleApp app(fname, LOGGING_INFO::BASIC_INFO);
    app.stop(); // Manually set app_is_running to false
    fs::remove(fname);
    std::cout << "[PASS] 3. test_app_stop_method\n";
}

int main() {
    std::cout << "--- Running Simple ConsoleApp Tests ---\n";
    
    test_app_init();
    test_app_init_path();
    test_app_stop_method();
    
    std::cout << "\nALL TESTS PASSED! \n";
    return 0;
}