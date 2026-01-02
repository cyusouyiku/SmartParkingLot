//
//  ParkingLot.cpp
//  SmartParkingLot
//
//  Created by 张宗煜 on 2026/1/1.
//

#include "ParkingLot.h"
#include "Car.hpp"
#include <iostream>
#include <stdexcept>

ParkingLot::ParkingLot(int capacity)
    : freeCount(capacity)
{
    if (capacity <= 0) {
        throw std::invalid_argument("停车场容量必须大于0");
    }
    spots.reserve(capacity);
    for (int i = 0; i < capacity; ++i) {
        spots.emplace_back(i, false);
    }
}

void ParkingLot::enter(Car& car) {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [this] { return freeCount > 0; });
    
    for (size_t i = 0; i < spots.size(); ++i) {
        if (!spots[i].isOccupied()) {
            spots[i].park(true, &car);
            freeCount--;
            std::cout << "车辆ID:" << car.carId << " 停入车位ID:" << spots[i].spotId << std::endl;
            cv.notify_all();
            break;
        }
    }
}

void ParkingLot::leave(Car& car){
    std::unique_lock<std::mutex> lock(mtx);
    for (size_t j = 0; j < spots.size(); ++j) {
        if (spots[j].isOccupied() && spots[j].parkedCar == &car) {
            spots[j].unpark(false, nullptr);
            freeCount++;
            std::cout << "车辆ID:" << car.carId << " 离开车位ID:" << spots[j].spotId << std::endl;
            cv.notify_all();
            return;
        }
    }
    std::cout << "警告: 未找到车辆ID:" << car.carId << " 在停车场中" << std::endl;
}

int ParkingLot::capacity() const {
    return static_cast<int>(spots.size());
}

int ParkingLot::available() const {
    std::lock_guard<std::mutex> guard(mtx);
    return freeCount;
}


