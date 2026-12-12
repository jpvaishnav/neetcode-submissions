/*
How solved - pure visualisation of different objects, and factories in mind
and copied syntax of virtual override() to extend the functionality
*/

class Vehicle {
public:
    virtual string getType() = 0;
};

class Car : public Vehicle {
public:
    string getType() override {
        return "Car";
    }
};

class Bike : public Vehicle {
public:
    string getType() override {
        return "Bike";
    }
};

class Truck : public Vehicle {
public:
    string getType() override {
        return "Truck";
    }
};

class VehicleFactory {
public:
    virtual Vehicle* createVehicle() = 0;
};

class CarFactory : public VehicleFactory {
    // Write your code here
    Vehicle* createVehicle() override
    {
        Vehicle * newCar = new Car();
        return newCar;
    }
};

class BikeFactory : public VehicleFactory {
    // Write your code here
    Vehicle* createVehicle() override
    {
        Vehicle * newBike = new Bike();
        return newBike;
    }
};

class TruckFactory : public VehicleFactory {
    // Write your code here
    Vehicle* createVehicle() override
    {
        Vehicle * newTruck = new Truck();
        return newTruck;
    }
};
