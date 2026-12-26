build:
	gcc src/main.c src/server.c src/request.c src/response.c -o bin/main

run: build
	./bin/main
