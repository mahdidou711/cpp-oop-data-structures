#include "BaseSensorBuffer.h"
#include "FastSensorBuffer.h"
#include "ListSensorBuffer.h"
#include "SensorData.h"
#include "VectorSensorBuffer.h"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

// Reads a whole text file into a string.
// Convenient for comparing outputs with the expected content.
std::string readWholeFile(const char* fileName) {
    std::ifstream input(fileName);
    std::ostringstream buffer;
    buffer << input.rdbuf();
    return buffer.str();
}

// Small helper that centralizes the display of test results.
void printStatus(const std::string& label, bool ok) {
    std::cout << label << ": " << (ok ? "yes" : "no") << '\n';
}

// Measures the execution time of read() for a given buffer type.
template <class Buffer>
double benchmark(Buffer& buffer, const char* inputFile, const char* outputFile) {
    const std::chrono::steady_clock::time_point start =
        std::chrono::steady_clock::now();

    buffer.read(inputFile, outputFile);

    const std::chrono::steady_clock::time_point end =
        std::chrono::steady_clock::now();

    return std::chrono::duration<double, std::milli>(end - start).count();
}

// Quick check of SensorData:
// parameterized constructor, copy constructor and operator=.
void runSensorDataChecks() {
    SensorData<int> original(3, 42);
    SensorData<int> copy(original);
    SensorData<int> assigned(0, 0);
    assigned = original;

    const bool originalOk =
        (original.getSensorId() == 3) && (original.getValue() == 42);
    const bool copyOk =
        (copy.getSensorId() == 3) && (copy.getValue() == 42);
    const bool assignOk =
        (assigned.getSensorId() == 3) && (assigned.getValue() == 42);

    printStatus("SensorData - parameterized constructor", originalOk);
    printStatus("SensorData - copy constructor", copyOk);
    printStatus("SensorData - assignment operator", assignOk);
}

// Checks the buffers on the small sensors.txt file.
void runSmallScenario() {
    const std::string expectedBuffer = "3 4\n3 6\n1 7\n1 10\n";
    const std::string expectedBase =
        "I am just a base buffer, I did not save any data actually. Sorry, human\n";

    BaseSensorBuffer<int> baseBuffer;
    VectorSensorBuffer<int> vectorBuffer;
    ListSensorBuffer<int> listBuffer;
    FastSensorBuffer<int> fastBuffer;

    baseBuffer.read("sensors.txt", "outputBase.txt");
    vectorBuffer.read("sensors.txt", "outputVector.txt");
    listBuffer.read("sensors.txt", "outputList.txt");
    fastBuffer.read("sensors.txt", "outputFast.txt");

    printStatus("BaseSensorBuffer - outputBase.txt",
                readWholeFile("outputBase.txt") == expectedBase);
    printStatus("VectorSensorBuffer - outputVector.txt",
                readWholeFile("outputVector.txt") == expectedBuffer);
    printStatus("ListSensorBuffer - outputList.txt",
                readWholeFile("outputList.txt") == expectedBuffer);
    printStatus("FastSensorBuffer - outputFast.txt",
                readWholeFile("outputFast.txt") == expectedBuffer);
}

// Runs the timing measurements on largedata.txt with float values.
void runLargeBenchmark() {
    VectorSensorBuffer<float> vectorBuffer;
    ListSensorBuffer<float> listBuffer;
    FastSensorBuffer<float> fastBuffer;

    const double vectorTime =
        benchmark(vectorBuffer, "largedata.txt", "outputVectorLarge.txt");
    const double listTime =
        benchmark(listBuffer, "largedata.txt", "outputListLarge.txt");
    const double fastTime =
        benchmark(fastBuffer, "largedata.txt", "outputFastLarge.txt");

    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Benchmark largedata.txt\n";
    std::cout << "VectorSensorBuffer<float> : " << vectorTime << " ms\n";
    std::cout << "ListSensorBuffer<float>   : " << listTime << " ms\n";
    std::cout << "FastSensorBuffer<float>   : " << fastTime << " ms\n";
}

int main() {
    runSensorDataChecks();
    runSmallScenario();
    runLargeBenchmark();
    return 0;
}
