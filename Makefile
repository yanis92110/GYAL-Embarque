# Tout se lance depuis la racine du dépôt.
CFLAGS = -O2 -std=c11 -Wall -Wextra
RESEAU = src/reseau.c src/mnist.c src/poids.c
.PHONY: test data etape1 etape2 etape3 etape4 quantize benchmark manifest clean

test:
	python3 -m unittest discover -s student-materials/tests
	python3 -m unittest discover -s tests

data:
	python3 student-materials/fetch_mnist.py data/mnist

etape1 etape2 etape3:
	mkdir -p build
	gcc $(CFLAGS) -o build/$@ src/$@.c -lm
	./build/$@
	python3 src/tracer_$@.py

etape4:
	mkdir -p build
	gcc $(CFLAGS) -o build/entrainer src/entrainer.c $(RESEAU) -lm
	./build/entrainer 42 0.01
	./build/entrainer 42 0.3
	./build/entrainer 43 0.3
	./build/entrainer 44 0.3
	gcc $(CFLAGS) -o build/tester src/tester.c $(RESEAU) -lm
	./build/tester
	python3 src/tracer_etape4.py

quantize:
	mkdir -p build
	gcc $(CFLAGS) -o build/quantize src/quantize.c src/quantification.c $(RESEAU) -lm
	./build/quantize
	python3 src/tracer_quantification.py

benchmark:
	python3 src/benchmark.py

manifest:
	python3 src/manifeste.py

clean:
	rm -rf build
