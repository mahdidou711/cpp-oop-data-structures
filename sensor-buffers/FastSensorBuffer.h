#pragma once

#include "BaseSensorBuffer.h"

#include <fstream>
#include <iostream>
#include <list>
#include <queue>
#include <unordered_map>

// This version speeds up store and retrieve operations by separating two roles:
// 1) a global list that keeps the actual FIFO order
// 2) a per-sensor structure holding iterators to the readings of each sensor.
template <class T>
class FastSensorBuffer : public BaseSensorBuffer<T> {
private:
    // Alias that makes the iterator type easier to read.
    using BufferIterator = typename std::list<SensorData<T>>::iterator;

    // Appends the reading to the global list, then records its iterator in the queue of that sensor.
    void store(SensorData<T>& data) override {
        globalBuffer.push_back(data);

        BufferIterator it = globalBuffer.end();
        --it;

        perSensor[data.getSensorId()].push(it);
    }

    // Retrieves the oldest reading of the requested sensor.

    void retrieve(int sensorIdx) override {
        typename std::unordered_map<int, std::queue<BufferIterator>>::iterator
            sensorIt = perSensor.find(sensorIdx);

        // If the sensor is not in the table, there is nothing to remove.
        if (sensorIt == perSensor.end()) {
            return;
        }

        // If the queue is empty, does nothing.
        if (sensorIt->second.empty()) {
            return;
        }

        // Gets the iterator to the oldest reading first.
        BufferIterator it = sensorIt->second.front();

        
        // Removes the iterator from the queue with pop(), then erases the element from the global list.
        sensorIt->second.pop();
        globalBuffer.erase(it);

        // If the sensor has no pending reading left, removes its hash table entry.
        if (sensorIt->second.empty()) {
            perSensor.erase(sensorIt);
        }
    }

    // Saves the final state of the buffer in global FIFO order.
    void saveBufferToFile(const char* outName) override {
        std::fstream output(outName, std::ios::out | std::ios::trunc);

        if (!output) {
            std::cerr << "Error: cannot open file " << outName
                      << '\n';
            return;
        }

        for (const SensorData<T>& data : globalBuffer) {
            output << data.getSensorId() << ' ' << data.getValue() << '\n';
        }
    }

    // Global list keeping the actual arrival order of the readings.
    std::list<SensorData<T>> globalBuffer;

    // For each sensor, a queue of iterators to its readings.
    // The front iterator therefore points to the oldest reading of that sensor still in the buffer.
    std::unordered_map<int, std::queue<BufferIterator>> perSensor;
};
