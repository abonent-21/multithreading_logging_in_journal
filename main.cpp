#include "logger.hpp"
#include <iostream>


int main(){
    
    Logger my_log_file("log.txt", LOGGING_INFO::BASIC_INFO);

    my_log_file.log_to_file("Hello World!", LOGGING_INFO::BASIC_INFO);
    
    std::cout << my_log_file.get_name_file() << "\n";
    std::cout << my_log_file.get_path_file() << "\n";

    my_log_file.set_new_name("new_log.txt");

    my_log_file.set_status(LOGGING_INFO::ERROR_INFO);

    my_log_file.log_to_file("Hello World!", LOGGING_INFO::BASIC_INFO);

    my_log_file.log_to_file("Send error message!", LOGGING_INFO::ERROR_INFO);

    my_log_file.set_new_filepath("/home/george/");

    my_log_file.log_to_file("Send error message to new folder!", LOGGING_INFO::ERROR_INFO);

    

    return 0;
}
