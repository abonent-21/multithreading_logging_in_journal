#pragma once

#include "logger.hpp"
#include <mutex>
#include <queue>
#include <thread>
#include <atomic>

struct UserMessage{
    std::string message;
    LOGGING_INFO log_status;
};


class ConsoleApp{
    public:
        ConsoleApp(const std::string& name_log_file, 
                   LOGGING_INFO base_state);
        ConsoleApp(const std::string& name_log_file,
                   LOGGING_INFO base_state,
                   const std::string& file_path);
        ~ConsoleApp();
        void run();
        void stop();
    private:
        Logger* LogFile;
        std::mutex queue_mutex;
        std::queue<UserMessage> msg_queue;
        std::thread write_in_log_thread;
        std::atomic<bool> app_is_running;

        void background_worker();
};
