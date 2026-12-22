.PHONY: build run client server test clean

build:
	cmake -S cpp -B build
	cmake --build build

run client: build
	./build/client

server: build
	./build/server

test: build
	cd build && ctest --output-on-failure

clean:
	cmake -E remove_directory build
