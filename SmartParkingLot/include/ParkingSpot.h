//
//  ParkingSpot.h
//  SmartParkingLot
//
//  Created by 张宗煜 on 2026/1/1.
//

#ifndef PARKINGSPOT_HPP
#define PARKINGSPOT_HPP

#include <mutex>
#include <condition_variable>
#include "Car.hpp"

class ParkingSpot {
public:
    const int spotId;
    Car* parkedCar;

    ParkingSpot(int spotId, bool occupied);
    ~ParkingSpot();

    void park(bool occupied, Car* parkedCar);
    void unpark(bool occupied, Car* parkedCar);
    bool isOccupied() const;

private:
    bool occupied;
    mutable std::mutex mtx;
    std::condition_variable cv;
};

#endif
