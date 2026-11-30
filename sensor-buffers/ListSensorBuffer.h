#pragma once

#include "BaseSensorBuffer.h"

#include <fstream>
#include <iostream>
#include <list>

// Derived class implementing a buffer with std::list.
template <class T>
class ListSensorBuffer : public BaseSensorBuffer<T> {
private:
    // Appends the received reading to the end of the list.
    void store(SensorData<T>& data) override {
        buffer.push_back(data);
    }

    // Looks for the oldest reading of the requested sensor.
    void retrieve(int sensorIdx) override {
        for (typename std::list<SensorData<T>>::iterator it = buffer.begin();
             it != buffer.end(); ++it) {
            if (it->getSensorId() == sensorIdx) {
                // Erases the first reading found for this sensor.
                buffer.erase(it);
                break;// leaves the loop after the removal
            }
        }
    }

    // Saves the final content of the buffer to a text file.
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
    std::list<SensorData<T>> buffer;
};
