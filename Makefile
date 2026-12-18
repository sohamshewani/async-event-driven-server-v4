all: main

main: src/main.o src/event_loop.o src/channel.o src/acceptor.o src/thread_pool.o
	g++ -o $@ $^ -lpthread -lboost_system -lboost_thread -lboost_date_time -lboost_filesystem -lboost_system -lboost_regex

test: tests/test_runner
	./tests/test_runner

test_integration: tests/test_integration_runner
	./tests/test_integration_runner

%.o: %.cpp src/%.cpp
	g++ -c -o $@ $^ -std=c++17 -g -Iinclude

clean:
	rm -f main tests/test_runner tests/test_integration_runner *.o
