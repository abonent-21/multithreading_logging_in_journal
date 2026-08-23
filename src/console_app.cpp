#include "console_app.hpp"
#include "logger.hpp"
#include <string>
#include <iostream>
#include <thread>
#include <chrono>
#include <stdexcept>

ConsoleApp::ConsoleApp(const std::string& name_log_file, 
                       LOGGING_INFO base_state): 
                       LogFile(new Logger(name_log_file, base_state)){}

ConsoleApp::ConsoleApp(const std::string& name_log_file, 
                       LOGGING_INFO base_state,
                       const std::string& file_path): 
                       LogFile(new Logger(name_log_file, base_state, file_path)){}

ConsoleApp::~ConsoleApp(){
    // if app while not run up
    if (write_in_log_thread.joinable()){
        write_in_log_thread.join();
    }
    delete LogFile;
}

void ConsoleApp::run() {
    app_is_running = true; // main var of running program
    write_in_log_thread = std::thread(&ConsoleApp::background_worker, this); //thread writing in file

    std::cout << "--ConsoleApp--\n";

    std::string current_file_name = LogFile->get_name_file();
    std::string current_path = "current directory";
    if (LogFile->get_path_file() != ""){
        // if init class object was with path;
        current_path = LogFile->get_path_file();
    } 
    LOGGING_INFO current_msg_status = LogFile->get_status();

    while (app_is_running) {
        std::cout << "\n=== MENU ===\n"
                  << "1) Write messages to log (continuous mode)\n"
                  << "2) Edit log file parameters (recreate logger)\n"
                  << "3) Change default message status\n"
                  << "4) Exit\n"
                  << "> ";
        
        int choice;
        std::cin >> choice;

        std::cin.ignore(10000, '\n');

        if (choice == 1) {
            // enter log mode
            std::cout << "\n--- LOGGING MODE ---\n"
                      << "File: " << current_file_name << "\n"
                      << "Path: " << current_path << "\n"
                      << "Default status (1 - BASIC, 2 - WARNING, 3 - ERROR): " << static_cast<int>(LogFile->get_status()) + 1 << "\n"
                      << "Current Status (1 - BASIC, 2 - WARNING, 3 - ERROR): " << static_cast<int>(current_msg_status) + 1 << "\n"
                      << "Type S1 or S2 or S3 to change current status\n"
                      << "(Type 'e' or 'exit' to return to menu)\n";

            
            
            while (true) {
                std::string msg_text;
                std::cout << "[Msg] >";
                
                std::getline(std::cin, msg_text); 

                if (msg_text == "e" || msg_text == "exit") {
                    std::cout << "Returning to main menu...\n";
                    break;
                }

                if (msg_text.empty()) {
                    continue; // ignore empty enters
                }

                if (msg_text == "S1" || msg_text == "S2" || msg_text == "S3"){

                    if (msg_text == "S1"){
                        current_msg_status = LOGGING_INFO::BASIC_INFO;
                    }
                    else if (msg_text == "S2"){
                        current_msg_status = LOGGING_INFO::WARNING_INFO;
                    }
                    else if (msg_text == "S3"){
                        current_msg_status = LOGGING_INFO::ERROR_INFO;
                    }

                    std::cout << "\n";
                    std::cout << "Current Status (1 - BASIC, 2 - WARNING, 3 - ERROR): " << static_cast<int>(current_msg_status) + 1 << "\n";
                    std::cout << "\n";

                    if (current_msg_status < LogFile->get_status()){
                        std::cout << "\n";
                        std::cout << "This status is lower than current.\n";
                        std::cout << "Message will not be written in log file.\n";
                        std::cout << "You can change default status in main menu.\n";
                        std::cout << "\n";
                    }

                    continue;
                }


                UserMessage new_msg;
                new_msg.message = msg_text;
                new_msg.log_status = current_msg_status; 
                
                queue_mutex.lock();
                msg_queue.push(new_msg);
                queue_mutex.unlock();
            }
        }
        else if (choice == 2) {
            // create new_file to log
            while(true){
                std::cout << "Enter new file name (e.g. newlog.txt): ";
                std::cin >> current_file_name;
                
                std::cout << "Enter full path (or type 'none' for current directory): ";
                std::cin >> current_path;

                queue_mutex.lock();


                if (LogFile != nullptr){
                    delete LogFile;
                    LogFile = nullptr;
                }

                try{
                    if (current_path == "none") {
                        LogFile = new Logger(current_file_name, current_msg_status); 
                        current_path = "current directory";
                    } else {
                        LogFile = new Logger(current_file_name, current_msg_status, current_path);
                    }

                    queue_mutex.unlock();
                    break;
                }catch(const std::invalid_argument& e){
                    std::cout << "\n";
                    std::cout << "Error in name or path\n";
                    std::cout << e.what() << '\n';
                    std::cout << "\n";
                    queue_mutex.unlock();
                    continue;
                }
                catch(const std::runtime_error& e){
                    std::cout << "\n";
                    std::cout << "Can`t open file in this directory\n";
                    std::cout << e.what() << '\n';
                    std::cout << "\n";
                    queue_mutex.unlock();
                    continue;
                }
                catch(...){
                    std::cout << "\n";
                    std::cout << "Error occured, try again\n";
                    std::cout << "\n";
                    queue_mutex.unlock();
                    continue;
                }

                queue_mutex.unlock();
            }
            std::cout << "Logger successfully updated!\n";
        }
        else if (choice == 3) {
            // change name status
            std::string status;

            while(true){
                std::cout << "Enter new status (1 - BASIC, 2 - WARNING, 3 - ERROR): ";
                std::getline(std::cin, status);
            
                if (status == "1" || status == "2" || status == "3") {
                    break; 
                }
        
                std::cout << "Invalid input. Please enter exactly 1, 2, or 3.\n\n";
            
            }
            int statusCode = std::stoi(status);
            current_msg_status = static_cast<LOGGING_INFO>(statusCode - 1);
            std::cout << "Status updated to " << statusCode << "!\n";
            LogFile->set_status(current_msg_status);
        }
        else if (choice == 4) {
            stop(); 
        }
        else {
            std::cout << "Invalid choice. Please try again.\n";
        }
    }
}

void ConsoleApp::stop(){
    app_is_running = false;
}

void ConsoleApp::background_worker(){
    while (app_is_running){
        queue_mutex.lock();
        if (msg_queue.empty() || LogFile == nullptr){
            queue_mutex.unlock();
            // to avoid over working processor
            std::this_thread::sleep_for(std::chrono::milliseconds(10)); 
            continue;
        }
        UserMessage msg = msg_queue.front();
        msg_queue.pop();
        LogFile->log_to_file(msg.message, msg.log_status);
        queue_mutex.unlock();
    }
}

