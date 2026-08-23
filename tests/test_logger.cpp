#include "../includes/logger.hpp"
#include <iostream>
#include <cassert>
#include <fstream>
#include <filesystem>
#include <stdexcept>
#include <string>

namespace fs = std::filesystem;

// Helper function to read file content (to verify what was written)
std::string read_file_content(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) return "";
    return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

// 1. Check basic initialization (getters return correct values)
void test_constructor_valid() {
    Logger logger("test1.log", LOGGING_INFO::BASIC_INFO);
    assert(logger.get_name_file() == "test1.log");
    assert(logger.get_status() == LOGGING_INFO::BASIC_INFO);
    assert(logger.get_path_file() == "");
    fs::remove("test1.log");
    std::cout << "[PASS] 1. test_constructor_valid\n";
}

// 2. Check exception generation on empty file name
void test_constructor_empty_name() {
    bool exception_caught = false;
    try {
        Logger logger("", LOGGING_INFO::BASIC_INFO);
    } catch (const std::invalid_argument& e) {
        exception_caught = true;
    }
    assert(exception_caught && "Should throw std::invalid_argument on empty name");
    std::cout << "[PASS] 2. test_constructor_empty_name\n";
}

// 3. Check physical file creation on disk
void test_file_creation() {
    std::string fname = "test3.log";
    {
        Logger logger(fname, LOGGING_INFO::BASIC_INFO);
    } // Destructor is called upon exiting the scope, closing the file
    assert(fs::exists(fname) && "File should be created on disk");
    fs::remove(fname);
    std::cout << "[PASS] 3. test_file_creation\n";
}

// 4. Check file creation along with a new directory
void test_file_creation_with_path() {
    std::string fname = "test4.log";
    std::string path = "test_dir_4";
    {
        Logger logger(fname, LOGGING_INFO::BASIC_INFO, path);
    }
    fs::path expected_path = fs::path(path) / fname;
    assert(fs::exists(expected_path) && "File and directory should be created");
    fs::remove_all(path); // Remove directory along with the file
    std::cout << "[PASS] 4. test_file_creation_with_path\n";
}

// 5. Check logger status change
void test_set_status() {
    Logger logger("test5.log", LOGGING_INFO::BASIC_INFO);
    logger.set_status(LOGGING_INFO::ERROR_INFO);
    assert(logger.get_status() == LOGGING_INFO::ERROR_INFO);
    fs::remove("test5.log");
    std::cout << "[PASS] 5. test_set_status\n";
}

// 6. Check log file name change (a new one should be created)
void test_set_new_name() {
    Logger logger("test6_old.log", LOGGING_INFO::BASIC_INFO);
    logger.set_new_name("test6_new.log");
    assert(logger.get_name_file() == "test6_new.log");
    assert(fs::exists("test6_new.log") && "New file should be created");
    
    fs::remove("test6_old.log");
    fs::remove("test6_new.log");
    std::cout << "[PASS] 6. test_set_new_name\n";
}

// 7. Check directory change (new directory and file should be created)
void test_set_new_filepath() {
    Logger logger("test7.log", LOGGING_INFO::BASIC_INFO);
    logger.set_new_filepath("test_dir_7");
    
    assert(logger.get_path_file() == "test_dir_7");
    assert(fs::exists("test_dir_7/test7.log") && "File should be created in new dir");
    
    fs::remove("test7.log"); // Remove the old file
    fs::remove_all("test_dir_7"); // Remove the new directory
    std::cout << "[PASS] 7. test_set_new_filepath\n";
}

// 8. Check successful logging (message status matches logger status)
void test_log_success() {
    std::string fname = "test8.log";
    Logger logger(fname, LOGGING_INFO::BASIC_INFO);
    logger.log_to_file("System started successfully", LOGGING_INFO::BASIC_INFO);
    
    std::string content = read_file_content(fname);
    assert(content.find("System started successfully") != std::string::npos);
    assert(content.find("BASIC") != std::string::npos);
    
    fs::remove(fname);
    std::cout << "[PASS] 8. test_log_success\n";
}

// 9. Check log filtering (WARNING message should NOT be written to ERROR logger)
void test_log_filtered() {
    std::string fname = "test9.log";
    Logger logger(fname, LOGGING_INFO::ERROR_INFO);
    logger.log_to_file("Low memory warning", LOGGING_INFO::WARNING_INFO);
    
    std::string content = read_file_content(fname);
    // Search for text, it should not be there
    assert(content.find("Low memory warning") == std::string::npos); 
    
    fs::remove(fname);
    std::cout << "[PASS] 9. test_log_filtered\n";
}

// 10. Check proper tag formatting (ERROR message logging)
void test_log_error_tag() {
    std::string fname = "test10.log";
    Logger logger(fname, LOGGING_INFO::BASIC_INFO);
    logger.log_to_file("Database connection lost", LOGGING_INFO::ERROR_INFO);
    
    std::string content = read_file_content(fname);
    assert(content.find("ERROR") != std::string::npos && "Should contain ERROR tag");
    
    fs::remove(fname);
    std::cout << "[PASS] 10. test_log_error_tag\n";
}

int main() {
    std::cout << "--- Running Logger Unit Tests ---\n";
    
    test_constructor_valid();
    test_constructor_empty_name();
    test_file_creation();
    test_file_creation_with_path();
    test_set_status();
    test_set_new_name();
    test_set_new_filepath();
    test_log_success();
    test_log_filtered();
    test_log_error_tag();
    
    std::cout << "\nALL TESTS PASSED! \n";
    return 0;
}