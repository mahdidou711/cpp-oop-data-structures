CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra

BUILD := build
MODULES := fractions bigint matrices sensor-buffers lists-trees solver

.PHONY: all $(MODULES) clean

all: $(MODULES)

$(MODULES): %: $(BUILD)/%

$(BUILD)/fractions: fractions/main.cpp fractions/fract.cpp fractions/fract.h
$(BUILD)/bigint: bigint/main.cpp bigint/BigInt.cpp bigint/BigInt.h
$(BUILD)/matrices: matrices/main.cpp matrices/MatrixBase.cpp matrices/MatrixBase.h \
	matrices/DynMatrix.h matrices/LinearMatrix.h
$(BUILD)/sensor-buffers: sensor-buffers/main.cpp $(wildcard sensor-buffers/*.h)
$(BUILD)/lists-trees: lists-trees/main.cpp $(wildcard lists-trees/*.h)
$(BUILD)/solver: solver/main.cpp solver/SolverSum.cpp solver/SolverSum.h

$(addprefix $(BUILD)/,$(MODULES)): | $(BUILD)
	$(CXX) $(CXXFLAGS) $(filter %.cpp,$^) -o $@

$(BUILD):
	mkdir -p $(BUILD)

clean:
	rm -rf $(BUILD)
