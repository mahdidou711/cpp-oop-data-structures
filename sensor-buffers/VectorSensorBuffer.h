#pragma once

#include "BaseSensorBuffer.h"

#include <fstream>
#include <iostream>
#include <vector>

// Derived class implementing a buffer with std::vector.
template <class T>
class VectorSensorBuffer : public BaseSensorBuffer<T> {
private:
    // Appends the received reading to the end of the buffer.
    void store(SensorData<T>& data) override {
        buffer.push_back(data);
    }

    // Looks for the oldest reading of the requested sensor.
    void retrieve(int sensorIdx) override {
        for (typename std::vector<SensorData<T>>::iterator it = buffer.begin();
             it != buffer.end(); ++it) {
            if (it->getSensorId() == sensorIdx) {
                // Erases the first reading found for this sensor.
                buffer.erase(it);
                break; // leaves the loop after the removal
            }
        }
    }

    // Saves the final state of the buffer to a text file.
    void saveBufferToFile(const char* outName) override {
        std::fstream output(outName, std::ios::out | std::ios::trunc);

        if (!output) {
            std::cerr << "Error: cannot open file " << outName
                      << '\n';
            return;
        }

        for (const SensorData<T>& data : buffer) {
            output << data.getSensorId() << ' ' << data.getValue() << '\n';
        }
    }

    // Underlying buffer container.
    std::vector<SensorData<T>> buffer;
};
