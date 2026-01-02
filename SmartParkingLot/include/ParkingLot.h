//
//  ParkingLot.h
//  SmartParkingLot
//
//  Created by 张宗煜 on 2026/1/1.
//
#ifndef PARKINGLOT_H
#define PARKINGLOT_H

#include <vector>
#include <mutex>
#include <condition_variable>
#include "ParkingSpot.h"
#include "Car.hpp"

class ParkingLot {
public:
    ParkingLot(int capacity);
    void enter(Car& car);
    void leave(Car& car);
    int capacity() const;
    int available() const;

private:
    std::vector<ParkingSpot> spots;
    int freeCount;
    mutable std::mutex mtx;
    std::condition_variable cv;
};

#endif
