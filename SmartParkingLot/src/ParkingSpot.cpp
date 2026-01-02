//
//  ParkingSpot.cpp
//  SmartParkingLot
//
//  Created by 张宗煜 on 2026/1/1.
//

#include "ParkingSpot.h"

ParkingSpot::ParkingSpot(int spotId, bool occupied)
    : spotId(spotId),
      occupied(occupied),
      parkedCar(nullptr)
{
}

ParkingSpot::~ParkingSpot()
{
}

void ParkingSpot::park(bool occupied, Car* parkedCar) {
    std::lock_guard<std::mutex> guard(mtx);
    if (!this->occupied) {
        this->occupied = occupied;
        this->parkedCar = parkedCar;
    }
}

void ParkingSpot::unpark(bool occupied, Car* parkedCar){
    std::lock_guard<std::mutex> guard(mtx);
    if (this->occupied){
        this->occupied = occupied;
        this->parkedCar = nullptr; 
    }
}

bool ParkingSpot::isOccupied() const {
    std::lock_guard<std::mutex> guard(mtx);
    return occupied;
}
