#pragma once

#include "SensorData.h"

#include <fstream>
#include <iostream>

// Base class of the sensor buffer.

template <class T>
class BaseSensorBuffer {
public:
    // Public virtual destructor: required when the object is handled through a base pointer.
    virtual ~BaseSensorBuffer() {}

    // Reads the input file instruction by instruction.
    // fName: source file name (e.g. sensors.txt)
    // outputFile: output text file name.
    void read(const char* fName, const char* outputFile) {
        // Opens the file for reading through an fstream.
        std::fstream input(fName, std::ios::in);

        // If opening fails, reports the problem and stops.
        if (!input) {
            std::cerr << "Error: cannot open file " << fName
                      << '\n';
            return;
        }

        int operation = 0;

        // Reads the operation code directly.
        while (input >> operation) {
            if (operation == 0) {
                // Case 0: storage instruction.
                int sensorId = 0;
                T value;

                // Reads the two values attached to instruction 0.
                if (!(input >> sensorId >> value)) {
                    // At a plain end of file, exits cleanly without reporting a false error.
                    if (input.eof()) {
                        break;
                    }
                    std::cerr << "Error: invalid store instruction\n";
                    break;
                }

                // Builds the SensorData object.
                SensorData<T> data(sensorId, value);

                // Delegates the processing to the virtual method.
                store(data);
            } else if (operation == 1) {
                // Case 1: data retrieval request.
                int sensorIdx = 0;

                // Reads the identifier of the requested sensor.
                if (!(input >> sensorIdx)) {
                    // An incomplete end of file must not trigger a false error.
                    if (input.eof()) {
                        break;
                    }
                    std::cerr << "Error: invalid retrieve instruction\n";
                    break;
                }

                // Delegates the processing to the virtual method.
                retrieve(sensorIdx);
            } else {
                // Safety net for an unexpected operation code.
                std::cerr << "Error: unknown operation code (" << operation
                          << ")\n";
            }
        }

        // Saves the final state of the buffer.
        saveBufferToFile(outputFile);
    }

private:
    // Stores nothing; only prints a message.
    virtual void store(SensorData<T>& data) {
        std::cout << "storing data " << data.getValue() << " from sensor "
                  << data.getSensorId() << '\n';
    }

    // Retrieves nothing; only prints a message.
    virtual void retrieve(int sensorIdx) {
        std::cout << "retrieving data from sensor " << sensorIdx << '\n';
    }

    // Writes the fixed message of the base buffer.
    virtual void saveBufferToFile(const char* outName) {
        std::fstream output(outName, std::ios::out | std::ios::trunc);

        if (!output) {
            std::cerr << "Error: cannot open file " << outName
                      << '\n';
            return;
        }

        output << "I am just a base buffer, I did not save any data actually. "
                  "Sorry, human\n";
    }
};
