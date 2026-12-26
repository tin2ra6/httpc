build:
	gcc src/main.c src/http.c src/request.c -o bin/main

run: build
	./bin/main
