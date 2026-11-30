#pragma once

// Template class representing one reading sent by a sensor: its identifier and the measured value.
template <class T>
class SensorData {
public:

    // Default constructor: sets the identifier to -1 and the value to its default.
    SensorData() : sensorId(-1), value(T()) {}
    // Parameterized constructor: initializes both attributes from the arguments.
    SensorData(int id, T v) : sensorId(id), value(v) {}

    // Copy constructor: copies both attributes.
    SensorData(const SensorData& other)
        : sensorId(other.sensorId), value(other.value) {}

    // Assignment operator: guards against self-assignment, then copies the attributes.
    SensorData& operator=(const SensorData& other) {
        if (this != &other) {
            sensorId = other.sensorId;
            value = other.value;
        }
        return *this;
    }

    // Getter for the sensor identifier.
    int getSensorId() const {
        return sensorId;
    }

    // Getter for the value: returns a const reference to avoid a needless copy.
    const T& getValue() const {
        return value;
    }

private:
    // Sensor identifier
    int sensorId;

    // Transmitted value
    T value;
};
