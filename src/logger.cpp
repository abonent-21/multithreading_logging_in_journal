#include "logger.hpp"
#include <chrono>
#include <fstream>
#include <stdexcept>
#include <ctime>
#include <iomanip>
#include <filesystem>


Logger::Logger(const std::string& name_file, 
               LOGGING_INFO status,
               const std::string& file_path){
    
    if (name_file == ""){
        throw std::invalid_argument("Name log file can not be empty!");
    }

    this->name_file = name_file;
    this->status = status;
    this->file_path = file_path;

    open_new_file(name_file, file_path);
}

void Logger::open_new_file(const std::string& name_file, const std::string& file_path){
    // init log file to create or add string in exist file
    // create path if path does not exist

    if (file_path != ""){
        std::filesystem::create_directories(file_path);
    }
    
    // use it to different type of end of path (/home/user/ or /home/user ) 
    std::filesystem::path path = file_path;
    std::filesystem::path fname = name_file;
    std::filesystem::path path_plus_name = file_path / fname;

    if (LogFile.is_open()){
        LogFile.close();
    }

    LogFile.open(path_plus_name.string(), std::ios::app);

    if (!LogFile.is_open()){
        throw std::runtime_error("Cannot create file. Invalid path or name");
    }

}

Logger::~Logger(){
    LogFile.close();
}

LOGGING_INFO Logger::get_status() const{
    return this->status;
}

std::string Logger::get_name_file() const{
    return this->name_file;
}

std::string Logger::get_path_file() const{
    return this->file_path;
}

void Logger::set_status(LOGGING_INFO new_status){
    this->status = new_status;
}

void Logger::set_new_filepath(const std::string& file_path){
    this->file_path = file_path;
    open_new_file(this->name_file, file_path);
}

void Logger::set_new_name(const std::string& new_name){
    this->name_file = new_name;
    open_new_file(new_name, this->file_path);
}

void Logger::log_to_file(const std::string& message, LOGGING_INFO status){
    
    int idx_current_status = static_cast<int>(this->status);
    int idx_new_status = static_cast<int>(status);
    
    //if current message idx status is highter than get status, skip logging
    if (idx_new_status < idx_current_status){
        return;
    }
    
    auto current_time = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(current_time);

    // make local time
    std::tm tm = *std::localtime(&t);
    
    std::string type_message;

    switch (status) {
        case LOGGING_INFO::BASIC_INFO:
            type_message = "BASIC";
            break;
        case LOGGING_INFO::WARNING_INFO:
            type_message = "WARNING";
            break;
        case LOGGING_INFO::ERROR_INFO:
            type_message = "ERROR";
            break;
        default:
            throw std::invalid_argument("Unknown log status!");
    }
    
    LogFile << type_message 
            << " " 
            << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") 
            << ":"
            << message
            << std::endl;

}


