#include "console_app.hpp"
#include <iostream>


int main(){
    ConsoleApp app("log.txt", LOGGING_INFO::WARNING_INFO);
    app.run();
    return 0;
}
