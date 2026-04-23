all: generator logger

generator: generator.c
	gcc -o generator generator.c

logger: logger.c
	gcc -o logger logger.c

clean:
	rm -f generator logger audit.log
