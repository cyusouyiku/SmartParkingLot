//
//  Car.hpp
//  SmartParkingLot
//
//  Created by 张宗煜 on 2026/1/1.
//

#ifndef CAR_HPP
#define CAR_HPP
#include <string>

class Car {
public:
    int carId;
    std::string carKind;

    Car(int carId, const std::string& carKind);
    ~Car();
};

#endif
