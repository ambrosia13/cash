build:

run: build
	clang src/main.c --output cash
	./cash

clean:
	rm ./cash
