build:
	rm -rf build
	cmake -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build

debug:
	rm -rf build
	cmake -B build -DCMAKE_BUILD_TYPE=Debug
	cmake --build build

clean:
	rm -rf build
	rm memstress_events.log
