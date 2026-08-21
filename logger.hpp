#pragma once
#include <fstream>
#include <string>


enum class LOGGING_INFO{
    BASIC_INFO,
    WARNING_INFO,
    ERROR_INFO,
};


class Logger{
    public:
        // init log file;
        Logger(const std::string& name_file, 
               LOGGING_INFO status,
               const std::string& file_path="");

        ~Logger(); // to close file
        
        LOGGING_INFO get_status() const;
        std::string get_name_file() const;
        std::string get_path_file() const;

        void set_status(LOGGING_INFO new_status);
        void set_new_name(const std::string& new_name);
        void set_new_filepath(const std::string& file_path);

        void log_to_file(const std::string& message, LOGGING_INFO status);
    protected:
        void open_new_file(const std::string& name_file, const std::string& file_path="");

    private:
        std::ofstream LogFile;
        std::string name_file;
        std::string file_path;
        LOGGING_INFO status;

        Logger(const Logger&);
        Logger& operator=(const Logger&);
};
