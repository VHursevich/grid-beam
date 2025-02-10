CXXFLAGS = -Wall -Wextra -pedantic -std=c++17 -O2

grid-beam: mapping.cpp simulator.hpp occupancy.hpp beam.hpp
	$(CXX) $(CXXFLAGS) mapping.cpp -o $@

check: test.cpp beam.hpp
	$(CXX) $(CXXFLAGS) test.cpp -o $@

map-tests: test_map.cpp simulator.hpp occupancy.hpp beam.hpp
	$(CXX) $(CXXFLAGS) test_map.cpp -o $@

.PHONY: test demo
test: check map-tests grid-beam
	./check
	./map-tests
	python3 roundtrip.py

demo: grid-beam
	./grid-beam scan 15 < workshop.txt | ./grid-beam ascii
	./grid-beam scan 15 < workshop.txt | ./grid-beam score workshop.txt
