configure:
   cmake --preset linux-ninja

build: configure
   cmake --build --preset linux-ninja

run: build
   ./build/FinalProject

clean:
   rm -rf ./build ./build-vs
