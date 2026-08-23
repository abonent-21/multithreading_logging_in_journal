all: lib/liblogger.so bin/app

bin/app: src/main.cpp src/console_app.cpp lib/liblogger.so
	g++ src/main.cpp src/console_app.cpp -o bin/app -I includes -L lib -llogger -Wl,-rpath,'$$ORIGIN/../lib' -std=c++17

lib/liblogger.so: src/logger.cpp
	g++ src/logger.cpp -o lib/liblogger.so -I includes -fPIC -shared -std=c++17

bin/test_logger: tests/test_logger.cpp lib/liblogger.so
	g++ tests/test_logger.cpp -o bin/test_logger -I includes -L lib -llogger -Wl,-rpath,'$$ORIGIN/../lib' -std=c++17

bin/test_console: tests/test_console_app.cpp src/console_app.cpp lib/liblogger.so
	g++ tests/test_console_app.cpp src/console_app.cpp -o bin/test_console -I includes -L lib -llogger -Wl,-rpath,'$$ORIGIN/../lib' -std=c++17 -pthread

test: bin/test_logger bin/test_console
	./bin/test_logger
	./bin/test_console

clean:
	rm -f bin/app lib/liblogger.so bin/test_logger bin/test_console